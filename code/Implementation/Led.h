#ifndef UNTITLED2_LED_H
#define UNTITLED2_LED_H

#include "ILed.h"
#include "IPin.h"

class Led final : public ILed
{
public:
    explicit Led(IPin& pin)
        : pin(pin)
    {
    }

    void Light() override
    {
        pin.Set();
    }

    void PutOut() override
    {
        pin.Reset();
    }

    void Toggle() override
    {
        pin.Toggle();
    }

private:
    IPin& pin;
};

#endif 