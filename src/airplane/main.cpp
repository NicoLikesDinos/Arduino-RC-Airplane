#include <Arduino.h>
#include <Servo.h>

#include "common/scheduler.h"
#include "common/radio_link.h"
#include "common/defines.h"

#include "airplane/pins.h"
#include "airplane/esc.h"

Servo servo;
ESC esc;

void HandleAttitudeSetpoint(const RADIO_LINK_MESSAGE& command) 
{
    // Placeholder for attitude control logic
    Serial.println("Received Attitude Setpoint Command (not implemented)");
}

void HandleDirectControl(const RADIO_LINK_MESSAGE& command) 
{
    servo.write(command.directControl.aileron + 90);
    esc.setThrottle(command.directControl.throttle);

    Serial.print("Aileron Angle: ");
    Serial.println(command.directControl.aileron);
    Serial.print("Throttle: ");
    Serial.println(command.directControl.throttle);
}

void ReceiveControlCommand() 
{
    RadioLink& radio = RadioLink::instance();
    RADIO_LINK_MESSAGE linkMessage;
    RADIO_LINK_MESSAGE lastControlInput = {}; 
    
    while (radio.receive(&linkMessage))
    {
        switch (linkMessage.header.messageType) 
        {
            case RADIO_LINK_MESSAGE_TYPE_COMMAND_DIRECT_CONTROL:
            case RADIO_LINK_MESSAGE_TYPE_COMMAND_ATTITUDE_SETPOINT:
                lastControlInput = linkMessage;
                break;
        }
    }

    if (lastControlInput.header.messageType == RADIO_LINK_MESSAGE_TYPE_COMMAND_DIRECT_CONTROL) 
    {
        HandleDirectControl(lastControlInput);
    }
    else if (lastControlInput.header.messageType == RADIO_LINK_MESSAGE_TYPE_COMMAND_ATTITUDE_SETPOINT) 
    {
        HandleAttitudeSetpoint(lastControlInput);
    }
}

void SendStatus() 
{
    Serial.println("Sending status update");

    RadioLink& radio = RadioLink::instance();
    RADIO_LINK_MESSAGE linkMessage = {};
    linkMessage.airplaneStatus.droppedMessageCount = radio.droppedMessageCount;
    linkMessage.airplaneStatus.batteryVoltage = map(analogRead(VOLTAGE_PIN), 0, 1023, 0, 255);
    radio.send(&linkMessage, RADIO_LINK_MESSAGE_TYPE_AIRPLANE_STATUS);
}

void setup() 
{
    Serial.begin(MONITOR_SPEED);
    Serial.println("Hello from Airplane!");
    servo.attach(SERVO_PIN);
    servo.write(0);

    RadioLink& radio = RadioLink::instance();
    // the integrated NRF24 in our chinarduino isn't wired to send interrupts
    if (radio.init(GROUND_STATION_RADIO_ADDRESS, AIRPLANE_RADIO_ADDRESS, RADIO_CE_PIN, RADIO_CSN_PIN)) 
    {
        Serial.println("RadioLink initialized successfully");
    } else 
    {
        Serial.println("Failed to initialize RadioLink");
    }

    esc.init(ESC_SIGNAL_PIN);
    Serial.println("ESC initialized successfully");

    Scheduler& scheduler = Scheduler::instance();
    scheduler.registerTask(SendStatus, 10000000);
    scheduler.registerTask(ReceiveControlCommand, 2000);
}

void loop() 
{
    Scheduler::instance().tick();
}