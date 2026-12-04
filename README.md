<!-- Vira_LLP README -->

<p align="center">
  <img src="assets/Vira_LLP_Banner.svg" alt="Vira_LLP — LoRa Link Protocol" width="100%">
</p>

<p align="center">
  <a href="https://github.com/admin3314/Vira_LLP/releases"><img src="https://img.shields.io/github/v/release/admin3314/Vira_LLP?style=for-the-badge&color=16b8aa" alt="Latest release"></a>
  <a href="https://github.com/admin3314/Vira_LLP/blob/main/LICENSE"><img src="https://img.shields.io/github/license/admin3314/Vira_LLP?style=for-the-badge&color=3977b8" alt="MIT License"></a>
  <a href="https://www.arduino.cc/"><img src="https://img.shields.io/badge/Arduino-compatible-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino compatible"></a>
  <a href="https://github.com/admin3314/Vira_LLP"><img src="https://img.shields.io/badge/Radio-SX1278%20%2F%20RA--01-263b53?style=for-the-badge" alt="SX1278 radio"></a>
</p>

<p align="center">
  <strong>A lightweight, packet-based LoRa communication library for SX1278 modules.</strong><br>
  Addressed communication, CRC validation, session-aware packet tracking, automatic ACK, broadcast and retransmission.
</p>

<p align="center">
  <a href="#features">Features</a> •
  <a href="#installation">Installation</a> •
  <a href="#hardware-connection">Hardware</a> •
  <a href="#quick-start">Quick start</a> •
  <a href="#examples">Examples</a> •
  <a href="#protocol-notes">Protocol</a>
</p>

---

## At a glance

| Item | Details |
|---|---|
| Library release | **1.0.0** |
| Protocol version | **2** |
| Radio modules | SX1278 / RA-01 |
| Example frequency | 433 MHz |
| Maximum payload | 32 bytes per packet |
| Tested hardware | Two Arduino UNO (ATmega328P) nodes |
| ESP8266 / ESP32 | Hardware verification pending |

## Features

- **Node addressing** — unicast packets with source and destination IDs.
- **Broadcast** — send to every listening node with `VIRA_BROADCAST`.
- **CRC-16 validation** — detect corrupted packets.
- **Session identification** — 32-bit session ID distinguishes packets from different sender sessions.
- **Automatic ACK** — unicast `LLP_DATA` packets are acknowledged by the receiver.
- **Duplicate detection** — prevents repeated processing during the receiver's current runtime session.
- **Packet visibility** — access packet ID, session ID, type, payload, RSSI, SNR and CRC status.
- **Manual retry** — retransmit the last stored packet with `resendLastPacket()`.
- **Two API levels** — simple text messaging and advanced packet-level communication.

## How communication works

The library adds a lightweight link layer above the SX1278 radio. For unicast DATA, the receiver sends an acknowledgement containing the sender session ID and packet ID. Broadcast packets do not use ACK.

```mermaid
flowchart LR
    A["Node 1<br/>Transmitter"] -->|"DATA · ID + Session"| B["Node 2<br/>Receiver"]
    B -->|"ACK · matching ID + Session"| A
    C["Broadcast sender"] -.->|"Broadcast · no ACK"| D["Listening nodes"]
```

## Installation

### Arduino IDE

1. Download the repository as a ZIP from GitHub.
2. In Arduino IDE, select **Sketch → Include Library → Add .ZIP Library...**.
3. Choose the downloaded ZIP file.
4. Open **File → Examples → Vira_LLP**.

You can also clone this repository into your Arduino libraries directory.

## Hardware connection

The included examples use an SX1278 / RA-01 module at 433 MHz with an Arduino UNO:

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

> **Power and voltage:** SX1278 is a 3.3V device. Use a suitable regulated 3.3V supply and ensure signal-level compatibility with your board. Never connect the module to 5V power.

Change CS, RESET and DIO0 in your sketch with `setPins(cs, reset, dio0)`. SPI pins are provided by the selected board's hardware SPI interface.

## Quick start

### Transmitter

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

### Receiver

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

> **Important:** A successful return from `send()` confirms that the radio transmission completed. It does **not** confirm remote delivery. For delivery confirmation, use the advanced API and check the ACK.

The simple `receive(String&, uint8_t&)` overload is intended for `LLP_DATA` text messages. Use `ViraPacket` for other packet types and binary payloads.

## Advanced API

Send a packet with an explicit type and byte payload:

```cpp
uint8_t payload[] = {0x10, 0x20, 0x30};
lora.send(2, LLP_DATA, payload, sizeof(payload));
```

Receive and inspect packet fields:

```cpp
ViraPacket packet;

if (lora.available() && lora.receive(packet)) {
    // packet.source
    // packet.destination
    // packet.sessionID
    // packet.packetID
    // packet.type
    // packet.length
    // packet.data
    // packet.crcOK
    // packet.rssi
    // packet.snr
}
```

For unicast `LLP_DATA`, the library sends an ACK automatically when the receiver processes the packet. The advanced transmitter example demonstrates matching the ACK to the sent session ID and packet ID, waiting for a response, and retrying the last packet. Broadcast packets do not use ACKs and are not stored as the retry packet.

## Examples

| Example | What it demonstrates |
|---|---|
| `01_Basic/BasicTransmitter` + `BasicReceiver` | Simple text messaging, sender ID, RSSI and SNR |
| `02_Advanced/AdvancedTransmitter` + `AdvancedReceiver` | Packet fields, ACK matching, retry and CRC status |

See [examples/README.md](examples/README.md) for upload instructions and details.

## Protocol notes

- Both communicating nodes must use the same protocol version. This release uses **protocol version 2** and is not wire-compatible with protocol version 1.
- `VIRA_MAX_DATA` is 32 bytes.
- `VIRA_BROADCAST` is `255`.
- Session IDs are generated from runtime values to distinguish sender sessions. They are not cryptographically secure and are not guaranteed to be globally unique.
- Duplicate detection is held in RAM and does not persist across a receiver reset.
- Radio frequency and regional transmission rules must be appropriate for your location and hardware.

## Test status

The Basic and Advanced example pairs have been run successfully on two Arduino UNO boards with SX1278 modules. Tests confirmed DATA reception, CRC validation, automatic ACK reception, broadcast behavior, session-ID handling and retransmission behavior. A retry occurred during testing and the corresponding ACK was subsequently received.

**Not yet verified:** ESP8266 and ESP32 hardware compatibility, long-duration reliability and performance testing.

## License

This project is distributed under the [MIT License](LICENSE).

## Author

Designed and programmed by **Mostafa Mir Mousavi**.

- GitHub: [@admin3314](https://github.com/admin3314)
- YouTube: [ViraMedar](https://youtube.com/@viramedar)
- Telegram: [@viramedar](https://t.me/viramedar)

---

<p align="center">
  <sub>ViraMedar · Vira_LLP 1.0.0 · LoRa Link Protocol</sub>
</p>
