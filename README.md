# Vira_LLP

**Vira_LLP** is a lightweight LoRa Link Protocol library for SX1278-based modules such as the RA-01. It provides addressed packets, CRC validation, session identification, automatic acknowledgements for unicast DATA packets, broadcast transmission, and manual packet retransmission.

- **Release:** 1.0.0
- **Protocol version:** 2
- **Radio:** SX1278 / RA-01
- **Default example frequency:** 433 MHz
- **Maximum payload:** 32 bytes per packet
- **Hardware tested:** Arduino UNO (ATmega328P), two-node tests
- **ESP8266 / ESP32:** architecture-neutral Arduino code is used, but these boards have not yet been hardware-tested with this release.

## Features

- Configurable CS, RESET, and DIO0 pins
- Unicast packets with source and destination IDs
- Broadcast using `VIRA_BROADCAST`
- CRC-16 packet validation
- 32-bit session ID to distinguish packets from different sender sessions
- Automatic ACK for unicast `LLP_DATA` packets
- Duplicate packet detection during the receiver's current runtime session
- Access to packet ID, session ID, RSSI, SNR, packet type, and payload
- Manual retransmission using `resendLastPacket()`
- Basic and advanced transmitter/receiver examples

## Installation

1. Download this repository as a ZIP file, or clone it into your Arduino libraries directory.
2. If installing from a ZIP, use **Sketch → Include Library → Add .ZIP Library...** in Arduino IDE.
3. Restart the Arduino IDE if the library does not appear.
4. Open an example from **File → Examples → Vira_LLP**.

## Hardware connection

The examples use the following pin assignment:

| SX1278 / RA-01 | Arduino UNO |
|---|---:|
| NSS / CS | D10 |
| RESET | D9 |
| DIO0 | D2 |
| SCK | D13 |
| MISO | D12 |
| MOSI | D11 |
| VCC | 3.3V |
| GND | GND |

The SX1278 is a **3.3V device**. Use a suitable regulated 3.3V supply and ensure signal-level compatibility with your board. Do not connect the module to 5V power.

The CS, RESET, and DIO0 pins can be changed in the sketch using `setPins(cs, reset, dio0)`. SPI pins are provided by the selected board's hardware SPI interface.

## Quick start: transmitter

```cpp
#include <Vira_LLP.h>

ViraLLP lora;

void setup() {
    Serial.begin(9600);
    lora.setPins(10, 9, 2);

    if (!lora.begin(1, 433E6)) {
        Serial.println("LoRa initialization failed");
        while (true) {}
    }

    lora.setReceiver(true);
}

void loop() {
    if (lora.send(2, "Hello from Vira_LLP")) {
        Serial.println("Message transmitted");
    }
    delay(3000);
}
```

A successful return from `send()` indicates that the radio transmission completed successfully. It does **not** by itself confirm that the remote node received the message. For delivery confirmation, use the advanced API and check the ACK, as demonstrated in `02_Advanced`.

## Quick start: receiver

```cpp
#include <Vira_LLP.h>

ViraLLP lora;

void setup() {
    Serial.begin(9600);
    lora.setPins(10, 9, 2);

    if (!lora.begin(2, 433E6)) {
        Serial.println("LoRa initialization failed");
        while (true) {}
    }

    lora.setReceiver(true);
}

void loop() {
    if (lora.available()) {
        String message;
        uint8_t sender;

        if (lora.receive(message, sender)) {
            Serial.print("From: ");
            Serial.println(sender);
            Serial.println(message);
        }
    }
}
```

The simple `receive(String&, uint8_t&)` overload is intended for `LLP_DATA` text messages. Use `ViraPacket` to inspect other packet types and binary payloads.

## Advanced API

The advanced API sends a packet with an explicit type and byte payload:

```cpp
uint8_t payload[] = {0x10, 0x20, 0x30};
lora.send(2, LLP_DATA, payload, sizeof(payload));
```

Receive packet fields with:

```cpp
ViraPacket packet;

if (lora.available() && lora.receive(packet)) {
    // Inspect packet.source, packet.destination, packet.sessionID,
    // packet.packetID, packet.type, packet.length, packet.data,
    // packet.crcOK, packet.rssi, and packet.snr.
}
```

For unicast `LLP_DATA`, the library sends an ACK automatically when the receiver processes the packet. The advanced transmitter example demonstrates matching the ACK to the sent session ID and packet ID, waiting for a response, and retrying the last packet. Broadcast packets do not use ACKs and are not stored as the retry packet.

## Protocol notes

- Both communicating nodes must use the same protocol version. This release uses **protocol version 2** and is not wire-compatible with protocol version 1.
- `VIRA_MAX_DATA` is 32 bytes.
- `VIRA_BROADCAST` is `255`.
- Session IDs are generated from runtime values to distinguish sender sessions. They are not cryptographically secure and are not guaranteed to be globally unique.
- Duplicate detection is held in RAM. It does not persist across a receiver reset.
- Radio frequency and regional transmission rules must be appropriate for the user's location and hardware.

## Examples

- `01_Basic/BasicTransmitter` and `01_Basic/BasicReceiver`: simple text messaging.
- `02_Advanced/AdvancedTransmitter` and `02_Advanced/AdvancedReceiver`: packet inspection, ACK matching, and retry demonstration.

See [examples/README.md](examples/README.md) for details.

## Current test status

The Basic and Advanced example pairs have been run successfully on two Arduino UNO boards with SX1278 modules. The tests confirmed DATA reception, CRC validation, automatic ACK reception, broadcast behavior, session-ID handling, and retransmission behavior. A retry was observed during testing and the corresponding ACK was subsequently received.

ESP8266 and ESP32 compatibility remains to be verified on physical hardware. Long-duration reliability and performance testing are also still pending.

## License

This project is distributed under the MIT License. See [LICENSE](LICENSE).

## Author

Designed and programmed by **Mostafa Mir Mousavi**.

- GitHub: https://github.com/admin3314
- YouTube: https://youtube.com/@viramedar
- Telegram: https://t.me/viramedar
