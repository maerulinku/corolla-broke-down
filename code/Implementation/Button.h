#ifndef UNTITLED2_BUTTON_H
#define UNTITLED2_BUTTON_H

#include "IButton.h"
#include "IPin.h"

class Button final : public IButton
{
public:
    explicit Button(IPin& pin)
        : pin(pin)
    {
    }

    bool IsPushed() const override
    {
        return pin.GetState();
    }

private:
    IPin& pin;
};

#endif // UNTITLED2_BUTTON_H
