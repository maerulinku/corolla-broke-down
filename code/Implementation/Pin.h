#ifndef UNTITLED2_IPIN_H
#define UNTITLED2_IPIN_H
#include <cassert>
#include <cstdint>

#include "IPin.h"

// Вспомогательные функции: вызывают метод регистра только если такой метод есть.
// Например, у GPIOC::IDR регистр только для чтения - Set и Toggle у него нет,
// поэтому для такого регистра эти операции просто ничего не делают.
namespace pin_detail
{
  template <typename T>
  auto Set(int, std::uint32_t mask) -> decltype(T::Set(mask), void())
  {
    T::Set(mask);
  }

  template <typename T>
  void Set(long, std::uint32_t)
  {
  }

  template <typename T>
  auto Toggle(int, std::uint32_t mask) -> decltype(T::Toggle(mask), void())
  {
    T::Toggle(mask);
  }

  template <typename T>
  void Toggle(long, std::uint32_t)
  {
  }
}

template <typename TPort, int pinNum>
class Pin final : public IPin
{
  public:
    void Set() override
    {
      pin_detail::Set<TPort>(0, uint8_t(1U) << pinNum);
    }

    void Reset() override
    {
      //TPort::Reset(uint8_t(1U) << pinNum);
    }

    void Toggle() override
    {
      pin_detail::Toggle<TPort>(0, uint8_t(1U) << pinNum);
    }

    bool GetState() const override
    {
      // Читаем состояние пина из регистра (для кнопки это GPIOC::IDR)
      return (TPort::Get() & (uint8_t(1U) << pinNum)) != 0U;
    }

};

#endif
