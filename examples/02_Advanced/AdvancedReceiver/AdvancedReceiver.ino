#include <Vira_LLP.h>

ViraLLP lora;
ViraPacket packet;

const uint8_t NODE_ID = 2;

void setup() {
    Serial.begin(9600);

    lora.setPins(10, 9, 2);

    if (!lora.begin(NODE_ID, 433E6)) {
        Serial.println(F("LoRa initialization failed"));
        while (true) {}
    }

    lora.setReceiver(true);

    Serial.println(F("Vira_LLP Advanced Receiver Ready"));
    Serial.println(F("Waiting for packets..."));
}

void loop() {
    if (!lora.available()) {
        return;
    }

    if (!lora.receive(packet)) {
        return;
    }

    Serial.println();
    Serial.println(F("Packet received"));

    Serial.print(F("Source: "));
    Serial.println(packet.source);

    Serial.print(F("Destination: "));
    Serial.println(packet.destination);

    Serial.print(F("Session ID: 0x"));
    Serial.println(packet.sessionID, HEX);

    Serial.print(F("Packet ID: "));
    Serial.println(packet.packetID);

    Serial.print(F("Type: 0x"));
    Serial.println(packet.type, HEX);

    Serial.print(F("Length: "));
    Serial.println(packet.length);

    Serial.print(F("RSSI: "));
    Serial.println(packet.rssi);

    Serial.print(F("SNR: "));
    Serial.println(packet.snr);

    Serial.print(F("CRC: "));
    Serial.println(packet.crcOK ? F("OK") : F("ERROR"));

    if (packet.type == LLP_DATA || packet.type == LLP_COMMAND ||
        packet.type == LLP_REQUEST || packet.type == LLP_RESPONSE) {

        Serial.print(F("Payload: "));
        for (uint8_t i = 0; i < packet.length; i++) {
            Serial.write(packet.data[i]);
        }
        Serial.println();
    }

    if (packet.destination == VIRA_BROADCAST) {
        Serial.println(F("Broadcast packet"));
    }

    if (packet.type == LLP_DATA) {
        Serial.println(F("DATA packet: ACK is handled automatically by the library"));
    }
}
