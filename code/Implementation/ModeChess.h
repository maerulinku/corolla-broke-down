#ifndef UNTITLED2_MODECHESS_H
#define UNTITLED2_MODECHESS_H

#include <array>
#include <cstddef>

#include "ILed.h"
#include "IMode.h"

// Режим "шахматка":
//   Init  -> горят чётные светодиоды (0, 2, 4, ...), нечётные погашены;
//   Work  -> все светодиоды инвертируются, т.е. теперь горят нечётные,
//            следующий вызов — снова чётные и т.д.
template <std::size_t Size>
class ModeChess final : public IMode
{
public:
    explicit ModeChess(const std::array<ILed*, Size>& leds)
        : leds(leds)
    {
    }

    void Init() override
    {
        // Зажигаем все светодиоды...
        for (auto led : leds)
        {
            led->Light();
        }

        // ...и гасим нечётные, оставляя гореть только чётные.
        // Используем Toggle (гасим уже горящий), чтобы не зависеть
        // от начального состояния LED — интерфейс ILed в примерах
        // гарантирует только Light() и Toggle().
        for (std::size_t i = 1; i < Size; i += 2)
        {
            leds[i]->Toggle();
        }
    }

    void Work() override
    {
        // Инвертируем все LED: чётные погаснут, нечётные загорятся
        // (и наоборот при следующем вызове).
        for (auto led : leds)
        {
            led->Toggle();
        }
    }

private:
    const std::array<ILed*, Size>& leds;
};

#endif // UNTITLED2_MODECHESS_H
