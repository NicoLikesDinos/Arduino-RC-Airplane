#ifndef RADIO_LINK_H
#define RADIO_LINK_H

#include <Arduino.h>
#include "RF24.h"

#define LINK_MAX_PACKET_LOSS 10

#define LINK_MAX_PAYLOAD_SIZE 32
#define LINK_PA_LEVEL RF24_PA_MAX
#define LINK_DATA_RATE RF24_1MBPS
#define LINK_RX_PIPE 1

typedef struct _RADIO_LINK_HEADER 
{
    uint16_t messageID;
    uint8_t  messageType;

} RADIO_LINK_HEADER, *PRADIO_LINK_HEADER;

typedef struct _RADIO_LINK_MESSAGE 
{
    RADIO_LINK_HEADER header;
    union 
    {
        struct
        {
            int8_t throttle;
            int8_t rudder;
            int8_t elevator;
            int8_t aileron;

        } directControl;

        struct
        {
            uint8_t throttle;
            int8_t  pitch;
            int8_t  yaw;
            int8_t  roll;

        } attitudeSetpoint;

        struct
        {
            uint8_t droppedMessageCount;
            uint8_t batteryVoltage;
        } airplaneStatus;

        uint8_t padding[LINK_MAX_PAYLOAD_SIZE - sizeof(RADIO_LINK_HEADER)];
    };

} RADIO_LINK_MESSAGE, *PRADIO_LINK_MESSAGE;
static_assert(sizeof(RADIO_LINK_MESSAGE) <= LINK_MAX_PAYLOAD_SIZE, "RADIO_LINK_MESSAGE size exceeds maximum payload size");

enum RADIO_LINK_MESSAGE_TYPE 
{
    RADIO_LINK_MESSAGE_TYPE_UNDEFINED = 0,
    RADIO_LINK_MESSAGE_TYPE_COMMAND_DIRECT_CONTROL,
    RADIO_LINK_MESSAGE_TYPE_COMMAND_ATTITUDE_SETPOINT,
    RADIO_LINK_MESSAGE_TYPE_AIRPLANE_STATUS,
    RADIO_LINK_MESSAGE_TYPE_COUNT,
};

class RadioLink 
{
    public:
        RadioLink(const RadioLink&) = delete;
        RadioLink& operator=(const RadioLink&) = delete;
        RadioLink(RadioLink&&) = delete;
        RadioLink& operator=(RadioLink&&) = delete;

        static RadioLink& instance();

        bool init(uint64_t txAddress, uint64_t rxAddress, uint8_t cePin, uint8_t csnPin, uint8_t intPin = -1, void (*irqHandler)() = nullptr);
        void send(PRADIO_LINK_MESSAGE msg, uint8_t type = RADIO_LINK_MESSAGE_TYPE_UNDEFINED);
        bool receive(PRADIO_LINK_MESSAGE msg);
        bool isConnected();

        uint8_t droppedMessageCount;
    
    private:
        RadioLink() = default;
        ~RadioLink() = default;

        RF24 radio;
        uint16_t outgoingMessageID;
        uint16_t incomingMessageID;
        bool receivedFirstMessage = false;
};

#endif // RADIO_LINK_H