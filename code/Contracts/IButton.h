#ifndef UNTITLED2_CONTRACTS_IBUTTON_H
#define UNTITLED2_CONTRACTS_IBUTTON_H

class IButton
{
public:
    virtual ~IButton() = default;

    virtual bool IsPushed() const = 0;
};

#endif // UNTITLED2_CONTRACTS_IBUTTON_H
