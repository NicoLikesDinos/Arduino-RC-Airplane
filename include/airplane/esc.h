#ifndef ESC_H
#define ESC_H

#include <Arduino.h>
#include <Servo.h>

class ESC
{
public:
    ESC()  = default;
    ~ESC() = default;

    void init(uint8_t signalPin);
    void setThrottle(uint16_t value);
    uint16_t getThrottle();

private:
    bool initialized = false;
    uint16_t throttle;
    Servo escServo;
};

#endif // ESC_H