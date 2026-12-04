
#ifndef VIRA_PACKET_H
#define VIRA_PACKET_H

#include <Arduino.h>

#define VIRA_SYNC 0xA5

#define VIRA_VERSION       2
#define VIRA_MAX_DATA      32
#define VIRA_HEADER_LEN    11
#define VIRA_CRC_LEN       2
#define VIRA_MAX_PACKET    45
#define VIRA_BROADCAST     255

#define LLP_DATA        0x01
#define LLP_COMMAND     0x02
#define LLP_ACK         0x03
#define LLP_CONFIG      0x04
#define LLP_PING        0x05
#define LLP_REQUEST     0x06
#define LLP_RESPONSE    0x07

struct __attribute__((packed)) ViraPacket
{
    uint8_t sync;
    uint8_t version;
    uint8_t source;
    uint8_t destination;
    uint32_t sessionID;
    uint8_t packetID;
    uint8_t type;
    uint8_t length;
    uint8_t data[VIRA_MAX_DATA];
    uint16_t crc;
    bool crcOK;
    int16_t rssi;
    int8_t snr;
};

#endif
