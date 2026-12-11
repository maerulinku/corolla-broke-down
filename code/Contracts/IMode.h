#ifndef UNTITLED2_CONTRACTS_IMODE_H
#define UNTITLED2_CONTRACTS_IMODE_H

class IMode
{
public:
    virtual ~IMode() = default;

    virtual void Work() = 0;
    virtual void Init() = 0;
};

#endif // UNTITLED2_CONTRACTS_IMODE_H
