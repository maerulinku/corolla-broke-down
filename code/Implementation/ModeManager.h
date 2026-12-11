#ifndef UNTITLED2_MODEMANAGER_H
#define UNTITLED2_MODEMANAGER_H

#include <array>
#include <cstddef>

#include "IMode.h"
#include "IModeManager.h"

// ћенеджер режимов: хранит массив режимов и знает, какой из них сейчас активен.
template <std::size_t Size>
class ModeManager final : public IModeManager
{
public:
    explicit ModeManager(const std::array<IMode*, Size>& modes)
        : modes(modes)
        // »ндекс последнего режима: тогда первый же вызов NextMode()
        // переключит нас на режим с индексом 0 и инициализирует его.
        , current(Size - 1U)
    {
    }

    void NextMode() override
    {
        current = (current + 1U) % Size;
        modes[current]->Init();   // новый режим всегда начинаетс€ с начала
    }

    void UpdateCurrentMode() override
    {
        modes[current]->Work();   // один шаг текущего режима
    }

private:
    const std::array<IMode*, Size>& modes;
    std::size_t current;
};

#endif // UNTITLED2_MODEMANAGER_H
