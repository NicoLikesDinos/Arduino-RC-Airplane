#include "common/radio_link.h"

RadioLink& RadioLink::instance() 
{
    static RadioLink inst;
    return inst;
}

bool RadioLink::init(uint64_t txAddress, uint64_t rxAddress, uint8_t cePin, uint8_t csnPin, uint8_t intPin, void (*irqHandler)())
{
    if (!radio.begin(cePin, csnPin)) 
    {
        return false;
    }

    if (intPin != -1 && irqHandler != nullptr) 
    {
        attachInterrupt(digitalPinToInterrupt(intPin), irqHandler, FALLING);
    }

    radio.setPALevel(LINK_PA_LEVEL);
    radio.setDataRate(LINK_DATA_RATE);
    radio.setAutoAck(false);
    radio.setPayloadSize(sizeof(RADIO_LINK_MESSAGE));

    radio.stopListening(txAddress);
    radio.openReadingPipe(LINK_RX_PIPE, rxAddress);
    radio.startListening();

    return true;
}

void RadioLink::send(PRADIO_LINK_MESSAGE msg, uint8_t type) 
{
    msg->header.messageID = ++outgoingMessageID;
    if (type != RADIO_LINK_MESSAGE_TYPE_UNDEFINED) 
    {
        msg->header.messageType = type;
    }

    radio.stopListening();
    radio.write(msg, sizeof(RADIO_LINK_MESSAGE));
    radio.startListening();
}

bool RadioLink::receive(PRADIO_LINK_MESSAGE msg) 
{
    if (radio.available()) 
    {
        radio.read(msg, sizeof(RADIO_LINK_MESSAGE));

        if (msg->header.messageID > incomingMessageID + 1 
                && droppedMessageCount < UINT8_MAX) 
        {
            droppedMessageCount += msg->header.messageID - incomingMessageID - 1;
        }
        else 
        {
            droppedMessageCount = 0;
        }

        incomingMessageID = msg->header.messageID;
        receivedFirstMessage = true;

        return true;
    }
    return false;
}

bool RadioLink::isConnected() 
{
    return receivedFirstMessage 
        && droppedMessageCount < LINK_MAX_PACKET_LOSS;
}