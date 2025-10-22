#include "airplane/esc.h"
#include "common/defines.h"

#define ARM_TIME_MS 3000
#define LOW_THROTTLE_US 1000
#define HIGH_THROTTLE_US 2000

void ESC::init(uint8_t signalPin)
{
    escServo.attach(signalPin);
    setThrottle(LOW_THROTTLE_US);

    delay(ARM_TIME_MS);

    initialized = true;
}

void ESC::setThrottle(uint16_t value)
{
    if (initialized == false) 
    {
        return;
    }

    if (value < MIN_MOTOR_THROTTLE) 
    {
        value = MIN_MOTOR_THROTTLE;
    }
    else if (value > MAX_MOTOR_THROTTLE) 
    {
        value = MAX_MOTOR_THROTTLE;
    }

    throttle = value;
    int pulseWidth = map(throttle, MIN_MOTOR_THROTTLE, MAX_MOTOR_THROTTLE, LOW_THROTTLE_US, HIGH_THROTTLE_US);
    escServo.writeMicroseconds(pulseWidth);
}