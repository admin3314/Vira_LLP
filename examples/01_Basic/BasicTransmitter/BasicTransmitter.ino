#include <Vira_LLP.h>

ViraLLP lora;

const uint8_t NODE_ID = 1;
const uint8_t RECEIVER_ID = 2;

const unsigned long SEND_INTERVAL = 3000UL;
unsigned long lastSend = 0;

void setup() {
    Serial.begin(9600);

    lora.setPins(10, 9, 2);

    if (!lora.begin(NODE_ID, 433E6)) {
        Serial.println(F("LoRa initialization failed"));
        while (true) {}
    }

    lora.setReceiver(true);

    Serial.println(F("Vira_LLP Basic Transmitter Ready"));
}

void loop() {
    if ((unsigned long)(millis() - lastSend) >= SEND_INTERVAL) {
        lastSend = millis();

        if (lora.send(RECEIVER_ID, "Hello from Vira_LLP")) {
            Serial.println(F("Message transmitted"));
        } else {
            Serial.println(F("Transmission failed"));
        }
    }
}
