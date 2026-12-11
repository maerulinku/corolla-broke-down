#ifndef UNTITLED2_CONTRACTS_IMODEMANAGER_H
#define UNTITLED2_CONTRACTS_IMODEMANAGER_H

class IModeManager
{
public:
    virtual ~IModeManager() = default;

    // Перейти к следующему режиму и привести его в начальное состояние
    virtual void NextMode() = 0;

    // Выполнить один шаг текущего режима
    virtual void UpdateCurrentMode() = 0;
};

#endif // UNTITLED2_CONTRACTS_IMODEMANAGER_H
