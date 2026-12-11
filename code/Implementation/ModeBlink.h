#ifndef UNTITLED2_MODEBLINK_H 
#define UNTITLED2_MODEBLINK_H

#include "ILed.h" 
#include "IMode.h"
#include <array> 
#include <cstddef>

template <std::size_t Size> 
class ModeBlink final : public IMode 
{ 
public: 
  explicit ModeBlink(const std::array<ILed*, Size>& leds) 
    : leds(leds) 
    {
    }
    
void Init() override
{
    for (ILed* led : leds)
    {
        led->Light();
    }
}

void Work() override
{
    for (auto led : leds)
    {
        led->Toggle();
    }
}
private: 
  const std::array<ILed*, Size>& leds; 
};
#endif // UNTITLED2_MODEBLINK_H