#ifndef UNTITLED2_ILED_H
#define UNTITLED2_ILED_H

class ILed
{
public:
    // Виртуальный деструктор нужен, чтобы корректно удалять объект
    // через указатель на интерфейс
    virtual ~ILed() = default;

    virtual void Light() = 0;
    virtual void PutOut() = 0;
    virtual void Toggle() = 0;
};

#endif // UNTITLED2_ILED_H
