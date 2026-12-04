#include <Vira_LLP.h>

ViraLLP lora;

const uint8_t NODE_ID = 2;

void setup() {
    Serial.begin(9600);

    lora.setPins(10, 9, 2);

    if (!lora.begin(NODE_ID, 433E6)) {
        Serial.println(F("LoRa initialization failed"));
        while (true) {}
    }

    lora.setReceiver(true);

    Serial.println(F("Vira_LLP Basic Receiver Ready"));
    Serial.println(F("Waiting for messages..."));
}

void loop() {
    if (lora.available()) {
        String message;
        uint8_t sender;

        if (lora.receive(message, sender)) {
            Serial.print(F("Message from node "));
            Serial.println(sender);

            Serial.print(F("Data: "));
            Serial.println(message);

            Serial.print(F("RSSI: "));
            Serial.println(lora.getLastRSSI());

            Serial.print(F("SNR: "));
            Serial.println(lora.getLastSNR());
        }
    }
}
