#include <array>
#include "rccregisters.hpp"    // for RCC
#include "gpioaregisters.hpp"  // for GPIOA
#include "gpiocregisters.hpp"  // for GPIOC
#include "Pin.h"               // for Pin
#include "Led.h"               // for Led
#include "Button.h"            // for Button
#include "ModeBlink.h"         // for ModeBlink
#include "ModeTree.h"          // for ModeTree
#include "ModeChess.h"         // for ModeChess
#include "ModeManager.h"       // for ModeManager

std::uint32_t SystemCoreClock = 16000000U;

extern "C" int __low_level_init(void)
{
  RCC::CR::HSION::On::Set();
  while (RCC::CR::HSIRDY::NotReady::IsSet())
  {
  }

  RCC::CFGR::SW::Hsi::Set();
  while (!RCC::CFGR::SWS::Hsi::IsSet())
  {
  }

  RCC::APB2ENR::SYSCFGEN::Enable::Set();
  return 1;
}

void delay(int cycles)
{
  for (int i = 0; i < cycles; ++i)
  {
    asm volatile ("");
  }
}

// ---------------- Светодиоды ----------------

Pin<GPIOC::ODR,5> pin5;
Pin<GPIOC::ODR,8> pin8;
Pin<GPIOC::ODR,9> pin9;
Pin<GPIOA::ODR,5> pin5a;

Led led1(pin5);
Led led2(pin8);
Led led3(pin9);
Led led4(pin5a);

constexpr std::uint32_t ledsCount = 4U;
std::array<ILed*, ledsCount> leds = {&led1, &led2, &led3, &led4};

// ---------------- Кнопка ----------------

// Кнопка B1 подключена к PC13 и при нажатии замыкает пин на землю.
// Поэтому на пине включаем внутреннюю подтяжку к питанию,
// а нажатие читаем как низкий уровень (см. BUTTON_ACTIVE_LOW).
// Для чтения состояния используем регистр IDR, а не ODR.
Pin<GPIOC::IDR,13> pinButton;
Button button(pinButton);

constexpr bool BUTTON_ACTIVE_LOW = true;

bool IsButtonPushed()
{
  const bool level = button.IsPushed();
  return BUTTON_ACTIVE_LOW ? !level : level;
}

// ---------------- Режимы ----------------

ModeBlink<ledsCount> modeBlink(leds);
ModeTree<ledsCount>  modeTree(leds);
ModeChess<ledsCount> modeChess(leds);

constexpr std::uint32_t modesCount = 3U;
std::array<IMode*, modesCount> modes = {&modeBlink, &modeTree, &modeChess};

ModeManager<modesCount> modeManager(modes);

constexpr std::uint32_t STEP_DELAY     = 1000000U; // задержка между шагами режима

int main(void)
{
  RCC::AHB1ENR::GPIOAEN::Enable::Set();
  RCC::AHB1ENR::GPIOCEN::Enable::Set();

  // Светодиоды — на выход
  GPIOA::MODER::MODER5::Output::Set();
  GPIOC::MODER::MODER5::Output::Set();
  GPIOC::MODER::MODER8::Output::Set();
  GPIOC::MODER::MODER9::Output::Set();

  // PC13 — вход с подтяжкой к питанию (кнопка)
  GPIOC::MODER::MODER13::Input::Set();
  GPIOC::PUPDR::PUPDR13::PullUp::Set();

  // Включаем первый режим
  modeManager.NextMode();

  bool wasPushed = IsButtonPushed();

  while (1)
  {
    // Один шаг текущего режима
    modeManager.UpdateCurrentMode();
    delay(STEP_DELAY);

    // Нажатие кнопки переключает на следующий режим
    const bool pushed = IsButtonPushed();
    if (pushed && !wasPushed)
    {
      modeManager.NextMode();
    }
    wasPushed = pushed;
  }
}
