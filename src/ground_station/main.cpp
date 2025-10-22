#include <Arduino.h>

#include "common/scheduler.h"
#include "common/radio_link.h"
#include "common/defines.h"

#include "ground_station/pins.h"
#include "ground_station/dual_shock_5.h"

int receiveSchedulerHandle = -1;

float mapf(float x, float inMin, float inMax, float outMin, float outMax) {
  return (x - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

void SendControlCommand() 
{
    DualShock5& controller = DualShock5::instance();
    static bool directControlMode = true;
    if (controller->getButtonClick(ButtonEnum::L1)) 
    {
        directControlMode = !directControlMode;
        Serial.print("Switched to ");
        Serial.println(directControlMode ? "Direct Control" : "Attitude Control");
    }

    RADIO_LINK_MESSAGE linkMessage = {};
    if (directControlMode) 
    {
        linkMessage.directControl.throttle = map(controller->getAnalogHat(RightHatY), 0, 255, 0, 100);
        linkMessage.directControl.elevator = map(controller->getAnalogHat(LeftHatY), 0, 255, -45, 45);
        linkMessage.directControl.aileron  = map(controller->getAnalogHat(RightHatX), 0, 255, MIN_SERVO_ANGLE, MAX_SERVO_ANGLE);
        linkMessage.directControl.rudder   = map(controller->getAnalogHat(LeftHatX), 0, 255, -45, 45);
        linkMessage.header.messageType     = RADIO_LINK_MESSAGE_TYPE_COMMAND_DIRECT_CONTROL;
    
        Serial.print("Elevator: ");
        Serial.print(linkMessage.directControl.elevator);
        Serial.print(", Aileron: ");
        Serial.print(linkMessage.directControl.aileron);
        Serial.print(", Rudder: ");
        Serial.println(linkMessage.directControl.rudder);
    } 
    else 
    {
        linkMessage.attitudeSetpoint.throttle = map(controller->getAnalogHat(RightHatY), 0, 255, 0, 100);
        linkMessage.attitudeSetpoint.pitch    = map(controller->getAnalogHat(LeftHatY), 0, 255, -30, 30);
        linkMessage.attitudeSetpoint.roll     = map(controller->getAnalogHat(RightHatX), 0, 255, -30, 30);
        linkMessage.attitudeSetpoint.yaw      = map(controller->getAnalogHat(LeftHatX), 0, 255, -30, 30);
        linkMessage.header.messageType        = RADIO_LINK_MESSAGE_TYPE_COMMAND_ATTITUDE_SETPOINT;
    }
    RadioLink::instance().send(&linkMessage);
}

void ReceiveStatus() 
{
    RadioLink& radio = RadioLink::instance();
    RADIO_LINK_MESSAGE linkMessage;

    static uint32_t lastStatusMS = UINT32_MAX;
    bool droppedWarning = false;
    uint8_t batteryVoltage = 0;

    while (radio.receive(&linkMessage))
    {
        switch (linkMessage.header.messageType)
        {
            case RADIO_LINK_MESSAGE_TYPE_AIRPLANE_STATUS: 
            {
                lastStatusMS = millis();

                droppedWarning = linkMessage.airplaneStatus.droppedMessageCount > 0;
                batteryVoltage = linkMessage.airplaneStatus.batteryVoltage;

                Serial.print("Dropped Messages: ");
                Serial.println(linkMessage.airplaneStatus.droppedMessageCount);
                Serial.print("Battery Voltage: ");
                Serial.println(mapf(batteryVoltage, 0, 255, 0, 10));
            } break;
        }

    }

    DualShock5& controller = DualShock5::instance();
    if (millis() - lastStatusMS > AIRPLANE_UPDATE_TICK_MS * 2) 
    {
        controller->setRumbleOn(255, 255);
    }
    else if (droppedWarning) 
    {
        controller->setRumbleOn(128, 128);
    }
    else 
    {
        controller->setRumbleOff();
    }

    constexpr float MIN_CELL_VOLTAGE = 3.5f;
    constexpr float MAX_CELL_VOLTAGE = 4.2f;
    constexpr float MIN_BATTERY_VOLTAGE = MIN_CELL_VOLTAGE * BATTERY_CELL_COUNT;
    constexpr float MAX_BATTERY_VOLTAGE = MAX_CELL_VOLTAGE * BATTERY_CELL_COUNT;

    float batteryLevel = mapf(mapf(batteryVoltage, 0, 255, 0, 10), MIN_BATTERY_VOLTAGE, MAX_BATTERY_VOLTAGE, 0.0f, 1.0f);
    controller->setLed((1.f - batteryLevel) * 255.f, batteryLevel * 255.f, 0);
}

void RadioIRQ() 
{
    Scheduler::instance().triggerNow(receiveSchedulerHandle);
}

void ControllerTask() 
{
    DualShock5::instance().task();
}

void setup() 
{
    Serial.begin(MONITOR_SPEED);
    Serial.println("Hello from Ground Station!");

    DualShock5& controller = DualShock5::instance();
    if (controller.init())
    {
        Serial.println("Controller initialized successfully");
    } else 
    {
        Serial.println("Failed to initialize Controller");
        delay(-1);
    }

    Serial.println("Waiting for controller to connect...");

    while (!controller->connected()) 
    {
        controller.task();
    }

    Serial.println("Controller connected successfully");

    RadioLink& radio = RadioLink::instance();
    if (radio.init(AIRPLANE_RADIO_ADDRESS, GROUND_STATION_RADIO_ADDRESS, RADIO_CE_PIN, RADIO_CSN_PIN, RADIO_INT_PIN, RadioIRQ)) 
    {
        Serial.println("Radio link initialized successfully");
    } else 
    {
        Serial.println("Failed to initialize radio link");
        delay(-1);
    }

    Scheduler& scheduler = Scheduler::instance();
    scheduler.registerTask(ControllerTask, 1000);
    scheduler.registerTask(SendControlCommand, 16000);
    receiveSchedulerHandle = scheduler.registerTask(ReceiveStatus, NO_INTERVAL);
}

void loop() 
{
    Scheduler::instance().tick();
}