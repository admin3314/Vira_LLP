#include <Vira_LLP.h>

ViraLLP lora;
ViraPacket packet;

const uint8_t NODE_ID = 1;
const uint8_t RECEIVER_ID = 2;

const unsigned long SEND_INTERVAL = 3000UL;
const unsigned long ACK_TIMEOUT = 1200UL;
const uint8_t MAX_RETRIES = 3;

unsigned long lastSend = 0;
unsigned long responseStarted = 0;

bool waitingForACK = false;
uint8_t sentPacketID = 0;
uint32_t sentSessionID = 0;
uint8_t retryCount = 0;

void setup() {
    Serial.begin(9600);

    lora.setPins(10, 9, 2);

    if (!lora.begin(NODE_ID, 433E6)) {
        Serial.println(F("LoRa initialization failed"));
        while (true) {}
    }

    lora.setReceiver(true);

    Serial.println(F("Vira_LLP Advanced Transmitter Ready"));
}

void loop() {
    if (!waitingForACK &&
        (unsigned long)(millis() - lastSend) >= SEND_INTERVAL) {

        lastSend = millis();

        const char payload[] = "Advanced Vira_LLP test";

        if (lora.send(RECEIVER_ID, LLP_DATA,
                      (uint8_t *)payload, sizeof(payload) - 1)) {

            sentPacketID = lora.getLastSentPacketID();
            sentSessionID = lora.getSessionID();

            waitingForACK = true;
            responseStarted = millis();
            retryCount = 0;

            Serial.print(F("Packet sent. ID: "));
            Serial.println(sentPacketID);
        } else {
            Serial.println(F("Transmission failed"));
        }
    }

    if (lora.available() && lora.receive(packet)) {
        if (waitingForACK &&
            packet.type == LLP_ACK &&
            packet.source == RECEIVER_ID &&
            packet.length == 5 &&
            packet.data[0] == (uint8_t)sentSessionID &&
            packet.data[1] == (uint8_t)(sentSessionID >> 8) &&
            packet.data[2] == (uint8_t)(sentSessionID >> 16) &&
            packet.data[3] == (uint8_t)(sentSessionID >> 24) &&
            packet.data[4] == sentPacketID) {

            Serial.println(F("ACK received"));
            waitingForACK = false;
            retryCount = 0;
        }
    }

    if (waitingForACK &&
        (unsigned long)(millis() - responseStarted) >= ACK_TIMEOUT) {

        if (retryCount < MAX_RETRIES) {
            retryCount++;

            Serial.print(F("Retry "));
            Serial.print(retryCount);
            Serial.print(F(" / "));
            Serial.println(MAX_RETRIES);

            if (lora.resendLastPacket()) {
                Serial.println(F("Packet resent"));
            } else {
                Serial.println(F("Retry transmission failed"));
            }

            responseStarted = millis();
        } else {
            Serial.println(F("ACK timeout. Giving up."));
            waitingForACK = false;
            retryCount = 0;
        }
    }
}
