#include "Vira_LLP.h"
#include <string.h>


ViraLLP::ViraLLP()
{
    deviceID = 0;
    sessionID = 0;
    lastRSSI = 0;
    lastSNR = 0;
    packetCounter = 0;
    lastSentPacketID = 0;
    lastPacketID = 0;
    lastSessionID = 0;
    lastPacketLength = 0;
    lastSourceID = VIRA_BROADCAST;
    lastPacketType = 0;
}

void ViraLLP::setPins(
uint8_t cs,
uint8_t rst,
uint8_t dio0
)
{

    radio.setPins(
        cs,
        rst,
        dio0
    );

}



bool ViraLLP::begin(uint8_t id, long frequency)
{
    if (id == VIRA_BROADCAST) {
        return false;
    }

    if (frequency < 137000000L || frequency > 525000000L) {
        return false;
    }

    deviceID = id;

    packetCounter = 0;
    lastSentPacketID = 0;
    lastPacketID = 0;
    lastSessionID = 0;
    lastPacketLength = 0;
    lastSourceID = VIRA_BROADCAST;
    lastPacketType = 0;

    if (!radio.begin(frequency)) {
        return false;
    }

    uint32_t seed =
        ((uint32_t)micros() << 16) ^
        ((uint32_t)analogRead(A0) << 6) ^
        (uint32_t)millis() ^
        ((uint32_t)deviceID << 24);

    if (seed == 0) {
        seed = 0xA5C31F27UL;
    }

    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;

    sessionID = seed;

    if (sessionID == 0) {
        sessionID = 0xA5C31F27UL;
    }

    return true;
}


bool ViraLLP::send(
    uint8_t destination,
    uint8_t type,
    uint8_t *data,
    uint8_t length
)
{
    return sendInternal(
        destination,
        type,
        data,
        length,
        destination != VIRA_BROADCAST
    );
}


bool ViraLLP::sendInternal(
    uint8_t destination,
    uint8_t type,
    uint8_t *data,
    uint8_t length,
    bool saveForRetry
)
{
    if (length > VIRA_MAX_DATA) {
        return false;
    }

    if (length > 0 && data == NULL) {
        return false;
    }

    uint8_t packet[VIRA_MAX_PACKET];
    uint8_t index = 0;

    packet[index++] = VIRA_SYNC;
    packet[index++] = VIRA_VERSION;
    packet[index++] = deviceID;
    packet[index++] = destination;

    packet[index++] = (uint8_t)sessionID;
    packet[index++] = (uint8_t)(sessionID >> 8);
    packet[index++] = (uint8_t)(sessionID >> 16);
    packet[index++] = (uint8_t)(sessionID >> 24);

    uint8_t packetID = packetCounter++;

    if (saveForRetry) {
        lastSentPacketID = packetID;
    }

    packet[index++] = packetID;
    packet[index++] = type;
    packet[index++] = length;

    for (uint8_t i = 0; i < length; i++) {
        packet[index++] = data[i];
    }

    uint16_t crc = ViraCRC::calculate(packet, index);

    packet[index++] = (uint8_t)(crc & 0xFF);
    packet[index++] = (uint8_t)(crc >> 8);

    if (saveForRetry) {
        memcpy(lastPacket, packet, index);
        lastPacketLength = index;
    }

    bool result = radio.send(packet, index);

    setReceiver(true);

    return result;
}





bool ViraLLP::available()
{
    return radio.available();
}






bool ViraLLP::receive(
    ViraPacket &packet
)
{
    uint8_t buffer[64];

    uint8_t len = radio.receive(buffer);

    if (len == 0) {
        return false;
    }


    // Minimum packet length: Header + CRC
    if (len < (VIRA_HEADER_LEN + VIRA_CRC_LEN) || len > sizeof(buffer)) {
        return false;
    }

    // Validate sync and version
    if (buffer[0] != VIRA_SYNC || buffer[1] != VIRA_VERSION) {
        return false;
    }

    uint8_t payloadLength = buffer[10];

    // Validate payload length
    if (payloadLength > VIRA_MAX_DATA) {
        return false;
    }

    // Validate complete packet length
    uint8_t expectedLength = VIRA_HEADER_LEN + payloadLength + VIRA_CRC_LEN;
    if (len != expectedLength) {
        return false;
    }

    uint16_t crcIndex = VIRA_HEADER_LEN + payloadLength;

    uint16_t receivedCRC =
        (uint16_t)buffer[crcIndex] |
        ((uint16_t)buffer[crcIndex + 1] << 8);

    uint16_t calculatedCRC =
        ViraCRC::calculate(buffer, crcIndex);

    if (receivedCRC != calculatedCRC) {
        return false;
    }

    // Validate destination
    if (buffer[3] != deviceID && buffer[3] != VIRA_BROADCAST) {
        return false;
    }

    // Fill packet structure
    packet.sync = buffer[0];
    packet.version = buffer[1];
    packet.source = buffer[2];
    packet.destination = buffer[3];

    packet.sessionID =
        (uint32_t)buffer[4] |
        ((uint32_t)buffer[5] << 8) |
        ((uint32_t)buffer[6] << 16) |
        ((uint32_t)buffer[7] << 24);

    packet.packetID = buffer[8];
    packet.type = buffer[9];
    packet.length = payloadLength;

    if (payloadLength > 0) {
        memcpy(packet.data, &buffer[VIRA_HEADER_LEN], payloadLength);
    }

    packet.crc = receivedCRC;
    packet.crcOK = true;

    // Read signal information after receiving the packet
    packet.rssi = getRSSI();
    packet.snr = getSNR();

    lastRSSI = packet.rssi;
    lastSNR = packet.snr;

    // Accept broadcast without ACK or duplicate filtering
    if (packet.destination == VIRA_BROADCAST) {
        return true;
    }

    // Handle duplicate packets
    if (
        packet.packetID == lastPacketID &&
        packet.sessionID == lastSessionID &&
        packet.source == lastSourceID &&
        packet.type == lastPacketType
    ) {

        if (packet.type == LLP_DATA) {
            sendACK(
                packet.source,
                packet.sessionID,
                packet.packetID
            );
        }

        return false;
    }

    lastPacketID = packet.packetID;
    lastSessionID = packet.sessionID;
    lastSourceID = packet.source;
    lastPacketType = packet.type;

    // Send ACK for data packets
    if (packet.type == LLP_DATA) {
        sendACK(
            packet.source,
            packet.sessionID,
            packet.packetID
        );
    }

    return true;
}


bool ViraLLP::receive(String &message, uint8_t &sender)
{
    ViraPacket packet;

    if (!receive(packet)) {
        return false;
    }

    if (packet.type != LLP_DATA) {
        return false;
    }

    char buffer[VIRA_MAX_DATA + 1];

    memcpy(buffer, packet.data, packet.length);
    buffer[packet.length] = '\0';

    message = buffer;
    sender = packet.source;

    return true;
}



void ViraLLP::setReceiver(
    bool enable
)
{
    radio.setReceiver(
        enable
    );
}




bool ViraLLP::sendACK(
    uint8_t destination,
    uint32_t acknowledgedSessionID,
    uint8_t acknowledgedPacketID
)
{
    uint8_t ackData[5];

    ackData[0] = (uint8_t)acknowledgedSessionID;
    ackData[1] = (uint8_t)(acknowledgedSessionID >> 8);
    ackData[2] = (uint8_t)(acknowledgedSessionID >> 16);
    ackData[3] = (uint8_t)(acknowledgedSessionID >> 24);
    ackData[4] = acknowledgedPacketID;

    delay(50);

    return sendInternal(
        destination,
        LLP_ACK,
        ackData,
        sizeof(ackData),
        false
    );
}



int16_t ViraLLP::getRSSI()
{

    return radio.getRSSI();

}



int8_t ViraLLP::getSNR()
{

    return radio.getSNR();

}


int16_t ViraLLP::getLastRSSI()
{
    return lastRSSI;
}


int8_t ViraLLP::getLastSNR()
{
    return lastSNR;
}

bool ViraLLP::sendRequest(
    uint8_t destination,
    uint8_t *data,
    uint8_t length
)
{

    return send(
        destination,
        LLP_REQUEST,
        data,
        length
    );

}



bool ViraLLP::sendResponse(
    uint8_t destination,
    uint8_t *data,
    uint8_t length
)
{

    return send(
        destination,
        LLP_RESPONSE,
        data,
        length
    );

}


uint8_t ViraLLP::getLastSentPacketID()
{
    return lastSentPacketID;
}

uint32_t ViraLLP::getSessionID()
{
    return sessionID;
}


bool ViraLLP::resendLastPacket()
{
    if (lastPacketLength == 0) {
        return false;
    }

    bool result = radio.send(lastPacket, lastPacketLength);

    setReceiver(true);

    return result;
}


bool ViraLLP::send(uint8_t destination, const char *message)
{
    if (message == NULL) return false;

    size_t length = strlen(message);

    if (length == 0 || length > VIRA_MAX_DATA) return false;

    return send(
        destination,
        LLP_DATA,
        (uint8_t *)message,
        (uint8_t)length
    );
}