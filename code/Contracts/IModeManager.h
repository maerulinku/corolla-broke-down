#ifndef UNTITLED2_CONTRACTS_IMODEMANAGER_H
#define UNTITLED2_CONTRACTS_IMODEMANAGER_H

class IModeManager
{
public:
    virtual ~IModeManager() = default;

    // ѕерейти к следующему режиму и привести его в начальное состо€ние
    virtual void NextMode() = 0;

    // ¬ыполнить один шаг текущего режима
    virtual void UpdateCurrentMode() = 0;
};

#endif // UNTITLED2_CONTRACTS_IMODEMANAGER_H
