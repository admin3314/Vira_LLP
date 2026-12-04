#ifndef VIRA_LLP_H
#define VIRA_LLP_H


#include <Arduino.h>

#include "ViraSX1278.h"
#include "ViraPacket.h"
#include "ViraCRC.h"


class ViraLLP
{

private:

    ViraSX1278 radio;

    uint8_t deviceID;
    uint32_t sessionID;
    uint8_t packetCounter;
    uint8_t lastSentPacketID;

    uint8_t lastPacket[VIRA_MAX_PACKET];
    uint8_t lastPacketLength;

    int16_t lastRSSI;
    int8_t lastSNR;

    uint8_t lastPacketID;
    uint32_t lastSessionID;
    uint8_t lastSourceID;
    uint8_t lastPacketType;



    bool sendACK(
        uint8_t destination,
        uint32_t acknowledgedSessionID,
        uint8_t acknowledgedPacketID
    );

    bool sendInternal(
        uint8_t destination,
        uint8_t type,
        uint8_t *data,
        uint8_t length,
        bool saveForRetry
    );



public:


    ViraLLP();

    void setPins(
        uint8_t cs,
        uint8_t rst,
        uint8_t dio0
    );


    bool begin(
        uint8_t id,
        long frequency
    );

    bool send(
        uint8_t destination,
        uint8_t type,
        uint8_t *data,
        uint8_t length
    );

    bool send(uint8_t destination, const char *message);

    bool available();

    bool receive(
        ViraPacket &packet
    );
    bool receive(String &message, uint8_t &sender);

    void setReceiver(
        bool enable
    );


    int16_t getRSSI();
    int8_t getSNR();
    int16_t getLastRSSI();
    int8_t getLastSNR();


    bool sendRequest(
        uint8_t destination,
        uint8_t *data,
        uint8_t length
    );


    bool sendResponse(
        uint8_t destination,
        uint8_t *data,
        uint8_t length
    );

    uint8_t getLastSentPacketID();
    uint32_t getSessionID();
    bool resendLastPacket();

};


#endif