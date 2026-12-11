#ifndef UNTITLED2_MODETREE_H
#define UNTITLED2_MODETREE_H

#include <array>
#include "ILed.h"
#include "IMode.h"

template <std::size_t Size>
class ModeTree final : public IMode
{
public:
    explicit ModeTree(const std::array<ILed*, Size>& leds)
        : leds(leds)
        , step(0U)
    {
    }

    void Init() override
    {
        for (auto led : leds)
        {
            led->Light();
        }
        step = 0U;
    }

    void Work() override
    {
        // Сначала по очереди зажигаем, затем по очереди гасим
        if (step == Size)
        {
            step = 0;
        }
        leds[step]->Toggle();
        ++step;
    }

private:
    const std::array<ILed*, Size>& leds;
    std::size_t step;
};

#endif // UNTITLED2_MODETREE_H
