#ifndef UNTITLED2_CONTRACTS_IPIN_H
#define UNTITLED2_CONTRACTS_IPIN_H

class IPin
{
  public:
    
    virtual void Set() = 0;
    virtual void Reset() = 0;
    virtual void Toggle() = 0;
    virtual bool GetState() const = 0;
};

#endif