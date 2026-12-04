# Vira_LLP — LoRa Link Protocol for Arduino

<p align="center">
  <img src="assets/Vira_LLP_Banner.svg" alt="Vira_LLP — LoRa Link Protocol" width="100%">
</p>

<p align="center">
  <a href="https://github.com/admin3314/Vira_LLP/releases"><img src="https://img.shields.io/github/v/release/admin3314/Vira_LLP?style=for-the-badge&color=16b8aa" alt="Latest Release"></a>
  <a href="https://github.com/admin3314/Vira_LLP/blob/main/LICENSE"><img src="https://img.shields.io/github/license/admin3314/Vira_LLP?style=for-the-badge&color=3977b8" alt="License"></a>
  <a href="https://www.arduino.cc/"><img src="https://img.shields.io/badge/Platform-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino"></a>
  <a href="https://github.com/admin3314/Vira_LLP"><img src="https://img.shields.io/badge/Radio-SX1278%20%2F%20RA--01-263b53?style=for-the-badge" alt="SX1278"></a>
</p>

<p align="center">
  **A lightweight, addressable and packet-based communication protocol for SX1278 LoRa modules.**
  <br>
  Designed to simplify structured device-to-device communication in Arduino projects.
</p>

<p align="center">
  [Features](#features) · [Architecture](#communication-architecture) · [Installation](#installation) · [Hardware](#hardware-connection) · [Quick Start](#quick-start) · [API Reference](#api-reference) · [Packet Structure](#packet-structure) · [Examples](#examples) · [Troubleshooting](#troubleshooting)
</p>

---

## Overview

**Vira_LLP** is an Arduino library that implements a lightweight link-layer communication protocol on top of SX1278-based LoRa radio modules.

Instead of dealing directly with raw radio packets, developers can use device addresses, packet types, session identifiers, CRC validation and acknowledgement messages through a simple programming interface.

The library provides two levels of access:

- **Simple communication:** Send and receive text messages with only a few lines of code.
- **Advanced communication:** Work directly with packet structures, binary payloads, packet types, session IDs, RSSI, SNR and acknowledgements.

Vira_LLP is designed for projects that need direct wireless communication between multiple embedded devices without requiring a Wi-Fi network, router or internet connection.

### Project information

| Property | Details |
|---|---|
| Library | Vira_LLP |
| Library version | 1.0.0 |
| Protocol version | 2 |
| Radio chipset | Semtech SX1278 |
| Compatible module family | SX1278 / RA-01 |
| Example frequency | 433 MHz |
| Maximum payload | 32 bytes |
| Maximum packet size | 45 bytes |
| Communication | Addressed, unicast and broadcast |
| Interface | SPI |
| License | MIT |

## Features

- **Device addressing:** Identify individual nodes using 8-bit device IDs.
- **Unicast communication:** Send packets to a specific destination.
- **Broadcast communication:** Send packets to all listening nodes.
- **CRC validation:** Detect corrupted packets before delivering them to the application.
- **Session identification:** Use a 32-bit session ID to distinguish communication sessions.
- **Automatic ACK:** Automatically acknowledge received unicast DATA packets.
- **Duplicate detection:** Detect repeated packets during the receiver's current runtime session.
- **Packet identification:** Assign an 8-bit packet ID to each transmitted packet.
- **Manual retransmission:** Retransmit the last stored packet using `resendLastPacket()`.
- **Packet type support:** DATA, COMMAND, ACK, CONFIG, PING, REQUEST and RESPONSE.
- **Signal information:** Read RSSI and SNR values.
- **Binary payloads:** Transmit application data as byte arrays.
- **Simple and advanced APIs:** Choose between text messaging and packet-level control.
- **Direct hardware control:** Configure CS, RESET and DIO0 pins.

## Communication Architecture

Vira_LLP provides a protocol layer between the application and the SX1278 radio driver.

```mermaid
flowchart TB
    APP["User Application"]
    LLP["Vira_LLP Protocol Layer"]
    RADIO["ViraSX1278 Radio Driver"]
    CHIP["SX1278 / RA-01 Module"]

    APP --> LLP
    LLP --> RADIO
    RADIO --> CHIP

    CHIP -.-> RADIO
    RADIO -.-> LLP
    LLP -.-> APP
```

### Unicast communication

When a node sends a unicast DATA packet, the receiving node validates the packet and automatically sends an ACK.

```mermaid
sequenceDiagram
    participant A as Node A
    participant B as Node B

    A->>B: DATA (Session ID + Packet ID + Payload)
    Note over B: Validate packet and CRC
    Note over B: Check for duplicate packet
    B-->>A: ACK (Session ID + Packet ID)
```

The ACK contains the original sender's session ID and packet ID. An application can use these values to identify which transmission was acknowledged.

**Important:** Automatic ACK generation is implemented only for packets with type `LLP_DATA`. Other packet types do not automatically receive an ACK.

### Broadcast communication

Broadcast packets use the reserved destination address `VIRA_BROADCAST` (`255`).

```mermaid
flowchart LR
    A["Broadcast Sender"] -->|"Broadcast Packet"| B["Node 1"]
    A -->|"Broadcast Packet"| C["Node 2"]
    A -->|"Broadcast Packet"| D["Node 3"]
```

Broadcast packets do not use automatic ACK. There is no confirmation that individual receiving nodes processed a broadcast.

---

## Installation

### Arduino IDE — ZIP installation

1. Open the [Vira_LLP GitHub repository](https://github.com/admin3314/Vira_LLP).
2. Download the repository as a ZIP file.
3. Open Arduino IDE.
4. Select **Sketch → Include Library → Add .ZIP Library...**
5. Select the downloaded ZIP file.
6. Wait for Arduino IDE to finish installing the library.

After installation, include the library in your sketch:

```cpp
#include <Vira_LLP.h>
```

### Manual installation

Extract the library into your Arduino libraries directory:

```text
Arduino/
└── libraries/
    └── Vira_LLP/
        ├── library.properties
        ├── keywords.txt
        ├── LICENSE
        ├── README.md
        ├── assets/
        │   └── Vira_LLP_Banner.svg
        ├── src/
        │   ├── Vira_LLP.h
        │   ├── Vira_LLP.cpp
        │   ├── ViraSX1278.h
        │   ├── ViraSX1278.cpp
        │   ├── ViraPacket.h
        │   ├── ViraCRC.h
        │   └── ViraCRC.cpp
        └── examples/
```

Restart Arduino IDE if the library does not appear immediately.

---

## Hardware Connection

Vira_LLP communicates with the SX1278 using the hardware SPI interface.

The following connection is used by the included Arduino UNO examples.

### Arduino UNO + SX1278 / RA-01

| SX1278 / RA-01 | Arduino UNO |
|---|---|
| NSS / CS | D10 |
| RESET | D9 |
| DIO0 | D2 |
| SCK | D13 |
| MISO | D12 |
| MOSI | D11 |
| VCC | 3.3V |
| GND | GND |

<sub>SPI pins are determined by the selected microcontroller board. Only CS, RESET and DIO0 are configured through the Vira_LLP API.</sub>

### Power requirements

**The SX1278 is a 3.3V device.**

- Use a stable, regulated 3.3V power supply.
- Do not connect the radio module directly to 5V.
- Check the logic-level requirements of your microcontroller.
- Keep radio power and ground connections stable.
- Use appropriate decoupling near the radio module.
- When using a 5V microcontroller such as Arduino UNO, use appropriate 3.3V logic-level shifting for signals going from the MCU to the SX1278 module.
- The SCK, MOSI, CS/NSS and RESET signals must not exceed the SX1278 input voltage limits.
- Do not connect 5V logic signals directly to the SX1278 module.

Incorrect power supply or voltage levels can cause initialization failures, unstable communication or permanent hardware damage.

### Configurable pins

The radio control pins can be configured in software:

```cpp
lora.setPins(CS_PIN, RESET_PIN, DIO0_PIN);
```

The SPI interface is initialized using the selected board's hardware SPI implementation.

---

## Quick Start

The following examples demonstrate basic text communication between two devices.

Both devices must use compatible radio settings and protocol versions.

### 1. Basic Transmitter

```cpp
#include <Vira_LLP.h>

ViraLLP lora;

void setup()
{
    Serial.begin(9600);

    lora.setPins(10, 9, 2);

    if (!lora.begin(1, 433E6))
    {
        Serial.println("LoRa initialization failed");
        while (true) {}
    }

    lora.setReceiver(true);

    Serial.println("Transmitter ready");
}

void loop()
{
    if (lora.send(2, "Hello from Vira_LLP"))
    {
        Serial.println("Transmission completed");
    }
    else
    {
        Serial.println("Transmission failed");
    }

    delay(3000);
}
```

### 2. Basic Receiver

```cpp
#include <Vira_LLP.h>

ViraLLP lora;

void setup()
{
    Serial.begin(9600);

    lora.setPins(10, 9, 2);

    if (!lora.begin(2, 433E6))
    {
        Serial.println("LoRa initialization failed");
        while (true) {}
    }

    lora.setReceiver(true);

    Serial.println("Receiver ready");
}

void loop()
{
    if (lora.available())
    {
        String message;
        uint8_t sender;

        if (lora.receive(message, sender))
        {
            Serial.print("Message from: ");
            Serial.println(sender);

            Serial.print("Message: ");
            Serial.println(message);

            Serial.print("RSSI: ");
            Serial.println(lora.getLastRSSI());

            Serial.print("SNR: ");
            Serial.println(lora.getLastSNR());
        }
    }
}
```

### Understanding the result

- The transmitter uses device ID `1`.
- The receiver uses device ID `2`.
- The transmitter sends a text message to destination `2`.
- The receiver accepts packets addressed to its own ID or the broadcast address.
- A valid unicast DATA packet is automatically acknowledged by the receiver.

**Transmission status is not delivery confirmation.** A successful return from `send()` means the radio transmission completed. It does not prove that the remote device received or processed the message. Use the advanced API to check the ACK.

---

## Advanced Communication

The advanced API gives access to packet types and raw byte payloads.

### Sending a custom packet

```cpp
uint8_t payload[] =
{
    0x10,
    0x20,
    0x30,
    0x40
};

bool result = lora.send(
    2,
    LLP_DATA,
    payload,
    sizeof(payload)
);
```

### Receiving packet information

```cpp
ViraPacket packet;

if (lora.available())
{
    if (lora.receive(packet))
    {
        Serial.print("Source: ");
        Serial.println(packet.source);

        Serial.print("Destination: ");
        Serial.println(packet.destination);

        Serial.print("Packet ID: ");
        Serial.println(packet.packetID);

        Serial.print("Session ID: ");
        Serial.println(packet.sessionID);

        Serial.print("Packet Type: ");
        Serial.println(packet.type);

        Serial.print("Payload Length: ");
        Serial.println(packet.length);

        Serial.print("RSSI: ");
        Serial.println(packet.rssi);

        Serial.print("SNR: ");
        Serial.println(packet.snr);

        Serial.print("CRC: ");
        Serial.println(packet.crcOK ? "OK" : "ERROR");
    }
}
```

### Sending a broadcast message

```cpp
lora.send(VIRA_BROADCAST, "Hello to all nodes");
```

Broadcast is useful for announcements, discovery messages and information that does not require individual delivery confirmation.

### Sending a request

```cpp
uint8_t requestData[] =
{
    0x01,
    0x02
};

lora.sendRequest(
    2,
    requestData,
    sizeof(requestData)
);
```

### Sending a response

```cpp
uint8_t responseData[] =
{
    0x10,
    0x20
};

lora.sendResponse(
    1,
    responseData,
    sizeof(responseData)
);
```

`sendRequest()` and `sendResponse()` are convenience functions that select the corresponding packet type. They do not implement a complete request/response transaction manager. The application is responsible for matching requests and responses.

---

## Acknowledgement Handling

Vira_LLP automatically generates an ACK when a valid, non-duplicate unicast DATA packet is received.

The ACK payload is five bytes:

| Byte | Description |
|---|---|
| 0 | Acknowledged Session ID — byte 0 |
| 1 | Acknowledged Session ID — byte 1 |
| 2 | Acknowledged Session ID — byte 2 |
| 3 | Acknowledged Session ID — byte 3 |
| 4 | Acknowledged Packet ID |

The four session ID bytes are transmitted in little-endian order.

### Checking an ACK in the application

The library does not provide a dedicated blocking `sendAndWaitForACK()` function. The application can inspect received packets and compare the ACK with the original transmission.

Example:

```cpp
uint8_t destination = 2;

if (lora.send(destination, "Test"))
{
    uint8_t sentPacketID = lora.getLastSentPacketID();
    uint32_t sentSessionID = lora.getSessionID();

    unsigned long startTime = millis();
    bool acknowledged = false;

    while (millis() - startTime < 1200)
    {
        if (lora.available())
        {
            ViraPacket packet;

            if (lora.receive(packet))
            {
                if (packet.type == LLP_ACK &&
                    packet.source == destination &&
                    packet.length == 5)
                {
                    uint32_t ackSessionID =
                        (uint32_t)packet.data[0] |
                        ((uint32_t)packet.data[1] << 8) |
                        ((uint32_t)packet.data[2] << 16) |
                        ((uint32_t)packet.data[3] << 24);

                    uint8_t ackPacketID = packet.data[4];

                    if (ackSessionID == sentSessionID &&
                        ackPacketID == sentPacketID)
                    {
                        acknowledged = true;
                        break;
                    }
                }
            }
        }
    }

    if (acknowledged)
    {
        Serial.println("ACK received");
    }
    else
    {
        Serial.println("ACK timeout");
    }
}
```

This example demonstrates ACK matching. A production application should also define its retry policy, timeout behavior and handling of other incoming packet types.

---

## API Reference

### Object creation

```cpp
ViraLLP lora;
```

Creates a Vira_LLP instance.

### `setPins()`

```cpp
void setPins(uint8_t cs, uint8_t rst, uint8_t dio0);
```

Configures the SX1278 control pins.

| Parameter | Description |
|---|---|
| `cs` | SPI chip-select pin |
| `rst` | Radio reset pin |
| `dio0` | Radio DIO0 pin |

### `begin()`

```cpp
bool begin(uint8_t id, long frequency);
```

Initializes the radio and the local device.

| Parameter | Description |
|---|---|
| `id` | Local device ID |
| `frequency` | Radio frequency in Hz |

Returns `true` when the radio initialization succeeds.

The driver checks the SX1278 version register and expects the value `0x12`.

Example:

```cpp
if (!lora.begin(1, 433E6))
{
    Serial.println("Initialization failed");
}
```

### `send()` — Text message

```cpp
bool send(uint8_t destination, const char *message);
```

Sends a text message using packet type `LLP_DATA`.

- `destination`: Target device ID or broadcast address.
- `message`: Null-terminated text string.

Returns `true` when the radio transmission completes successfully.

The message must contain between 1 and 32 bytes.

### `send()` — Custom packet

```cpp
bool send(
    uint8_t destination,
    uint8_t type,
    uint8_t *data,
    uint8_t length
);
```

Sends a packet with an explicitly selected type and byte payload.

| Parameter | Description |
|---|---|
| `destination` | Target device ID |
| `type` | Packet type |
| `data` | Payload byte array |
| `length` | Payload size, maximum 32 bytes |

Returns `false` if the payload exceeds the maximum size, the data pointer is invalid for a non-zero length, or the radio transmission fails.

The advanced packet API supports zero-length payloads. The text-message overload requires a payload between 1 and 32 bytes.

### `available()`

```cpp
bool available();
```

Checks whether the radio reports a received packet ready for reading.

Returns `true` when a packet is available and no hardware payload CRC error is reported.

Full protocol validation is performed by `receive()`.

### `receive()` — Advanced

```cpp
bool receive(ViraPacket &packet);
```

Reads and validates a received packet.

The function checks:

- Minimum and maximum packet size.
- Synchronization byte.
- Protocol version.
- Payload length.
- Complete packet length.
- CRC.
- Destination address.
- Duplicate packet information.

On success, it fills the supplied `ViraPacket` structure.

A valid unicast `LLP_DATA` packet is automatically acknowledged.

### `receive()` — Text message

```cpp
bool receive(String &message, uint8_t &sender);
```

Receives a text DATA message.

| Parameter | Description |
|---|---|
| `message` | Receives the message text |
| `sender` | Receives the source device ID |

This overload only returns packets with type `LLP_DATA`. Use the advanced overload for other packet types and binary payloads.

### `setReceiver()`

```cpp
void setReceiver(bool enable);
```

Controls the radio receiver mode.

```cpp
lora.setReceiver(true);
```

Enables continuous receive mode.

```cpp
lora.setReceiver(false);
```

Places the radio in standby mode.

Call `setReceiver(true)` after successful initialization when the device needs to receive packets.

### Signal information

```cpp
int16_t getRSSI();
int8_t getSNR();

int16_t getLastRSSI();
int8_t getLastSNR();
```

| Function | Description |
|---|---|
| `getRSSI()` | Reads the current radio RSSI register |
| `getSNR()` | Reads the current radio SNR register |
| `getLastRSSI()` | Returns RSSI stored for the last accepted packet |
| `getLastSNR()` | Returns SNR stored for the last accepted packet |

RSSI is returned in dBm. SNR is returned in dB.

### Request and response

```cpp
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
```

Convenience functions for sending `LLP_REQUEST` and `LLP_RESPONSE` packets.

They use the same payload-size and transmission rules as the advanced `send()` function.

### Packet and session information

```cpp
uint8_t getLastSentPacketID();
uint32_t getSessionID();
```

| Function | Description |
|---|---|
| `getLastSentPacketID()` | Returns the packet ID of the last unicast packet stored in the retry buffer. |
| `getSessionID()` | Returns the local session ID |

### Manual retransmission

```cpp
bool resendLastPacket();
```

Attempts to transmit the last packet stored in the retry buffer.

The packet is transmitted with its original packet ID and session ID.

Returns `false` if no packet is stored or the radio transmission fails.

**Implementation note:** The retry buffer stores outgoing unicast packets. Broadcast packets and internally generated ACK packets are excluded from the retry buffer. Calling `resendLastPacket()` retransmits the last stored unicast packet using its original packet ID and session ID.

---

## Packet Structure

Vira_LLP protocol version 2 uses a compact packet format.

| Field | Size | Description |
|---|---:|---|
| SYNC | 1 byte | Synchronization marker |
| VERSION | 1 byte | Protocol version |
| SOURCE | 1 byte | Sender device ID |
| DESTINATION | 1 byte | Destination device ID |
| SESSION ID | 4 bytes | Sender session identifier |
| PACKET ID | 1 byte | Packet sequence identifier |
| TYPE | 1 byte | Packet type |
| LENGTH | 1 byte | Payload length |
| PAYLOAD | 0–32 bytes | Application data |
| CRC | 2 bytes | Packet integrity check |

**Fixed header size:** 11 bytes

**Maximum payload:** 32 bytes

**CRC size:** 2 bytes

**Maximum packet size:** 45 bytes

### Synchronization byte

```cpp
#define VIRA_SYNC 0xA5
```

Identifies the beginning of a Vira_LLP packet.

### Protocol version

```cpp
#define VIRA_VERSION 2
```

Identifies the packet format version.

Nodes using incompatible protocol versions cannot communicate using this packet format.

### Device addressing

```cpp
#define VIRA_BROADCAST 255
```

Device IDs are 8-bit values. The value `255` is reserved for broadcast addressing.

### Session ID

Each device generates a 32-bit session identifier during initialization.

The session ID is derived from runtime values, including `micros()`, `millis()`, `analogRead(A0)` and the device ID, followed by a bit-mixing operation.

Its purpose is to distinguish packets from different sender sessions, including after a sender restarts.

The session ID is not cryptographically secure and is not guaranteed to be globally unique.

### Packet ID

Each constructed outgoing packet receives an 8-bit packet ID.

The counter is reset when `begin()` is called.

The packet ID is used together with the session ID and source address when identifying duplicate packets and matching acknowledgements.

### CRC

Vira_LLP uses a 16-bit CRC calculation.

- Initial value: `0xFFFF`
- Reflected polynomial: `0xA001`
- CRC is calculated over the packet bytes from SYNC through PAYLOAD.
- The CRC is transmitted low byte first, followed by high byte.

CRC validation helps detect corrupted packets. It does not provide encryption or authentication.

---

## Packet Types

The library defines the following packet types:

| Constant | Value | Description |
|---|---:|---|
| `LLP_DATA` | `0x01` | Application data |
| `LLP_COMMAND` | `0x02` | Command packet |
| `LLP_ACK` | `0x03` | Acknowledgement |
| `LLP_CONFIG` | `0x04` | Configuration packet |
| `LLP_PING` | `0x05` | Ping packet |
| `LLP_REQUEST` | `0x06` | Request packet |
| `LLP_RESPONSE` | `0x07` | Response packet |

These constants identify packet types. Application-specific processing for COMMAND, CONFIG, PING, REQUEST and RESPONSE must be implemented by the developer.

Automatic acknowledgement is currently associated with `LLP_DATA` only.

---

## Duplicate Detection and Reliability

Vira_LLP maintains information about the last accepted packet.

The duplicate comparison uses:

- Packet ID
- Session ID
- Source device ID
- Packet type
- Duplicate detection is applied to unicast packets. Broadcast packets bypass duplicate filtering and are accepted each time they pass packet validation.

If a matching packet is received again, it is treated as a duplicate and is not delivered as a new packet.

For a duplicate DATA packet, the receiver sends the ACK again. This allows a sender to receive an acknowledgement even if the previous ACK was lost.

### Important limitations

- Duplicate information is stored in RAM.
- The duplicate record is cleared when the receiver is initialized or reset.
- Only the last accepted packet is tracked; this is not a multi-packet replay window.
- Session IDs are not cryptographic identifiers.
- ACK generation does not guarantee application-level delivery or processing.
- Applications must implement their own timeout and retry policies when required.

Vira_LLP provides packet validation and basic link-layer acknowledgement behavior. It should not be treated as a guaranteed-delivery transport protocol.

---

## Examples

The repository includes basic and advanced examples.

| Example | Description |
|---|---|
| `01_Basic/BasicTransmitter` | Sends simple text messages |
| `01_Basic/BasicReceiver` | Receives text messages and displays sender and signal information |
| `02_Advanced/AdvancedTransmitter` | Demonstrates packet-level transmission and ACK matching |
| `02_Advanced/AdvancedReceiver` | Displays packet metadata and handles received packets |

Open the examples through:

**Arduino IDE → File → Examples → Vira_LLP**

See [`examples/README.md`](examples/README.md) for additional information.

---

## Compatibility and Test Status

### Hardware verification

The current library has been tested using:

| Platform | Radio | Status |
|---|---|---|
| Arduino UNO (ATmega328P) | SX1278 / RA-01 | Tested |
| ESP8266 | SX1278 | Hardware verification pending |
| ESP32 | SX1278 | Hardware verification pending |

The library metadata may declare broad Arduino architecture support, but that declaration should not be interpreted as completed hardware verification on every platform.

### Tests performed on Arduino UNO

Testing with two Arduino UNO boards and SX1278 modules included:

- Radio initialization and SX1278 version detection.
- Unicast DATA transmission and reception.
- Packet CRC validation.
- Automatic ACK generation and reception.
- ACK matching using session ID and packet ID.
- Broadcast communication.
- Maximum 32-byte payload reception.
- Sender restart and session ID changes.
- Receiver restart and communication recovery.
- Duplicate packet handling.
- Manual packet retransmission.

The Basic and Advanced communication examples were successfully operated on the UNO test setup. Retransmission was observed during testing, and subsequent ACK reception was verified.

ESP8266 and ESP32 compatibility, long-duration operation and broader reliability testing remain to be verified.

---

## Troubleshooting

### LoRa initialization failed

Check the following:

- CS, RESET and DIO0 pin assignments.
- 3.3V supply and ground connections.
- SPI wiring.
- SX1278 module condition.
- Radio version register.

The current driver expects the SX1278 version register to return `0x12`.

### No packets received

Check:

- Both nodes use the same frequency.
- Both nodes use the same protocol version.
- The destination ID matches the receiver ID, or the packet uses broadcast addressing.
- Both radio modules have stable power.
- The receiver has called `setReceiver(true)`.
- SPI wiring and radio control pins are correct.

### Packets are received but ACK is not detected

Check:

- The receiver successfully validates the incoming packet.
- The packet type is `LLP_DATA`.
- The ACK source address matches the expected destination.
- The ACK payload contains the correct session ID and packet ID.
- The application is checking for `LLP_ACK`, not `LLP_DATA`.

### Communication is unstable

Check the radio supply, antenna, wiring and physical distance. Also verify that the selected frequency is supported by the module and permitted in your region.

---

## Limitations and Security

Vira_LLP is designed as a lightweight communication protocol for embedded applications.

The current implementation has several important limitations:

- No encryption is provided.
- CRC is used for error detection, not authentication.
- Session IDs are not cryptographically secure.
- There is no built-in application-level delivery guarantee.
- There is no built-in multi-packet receive window.
- There is no automatic request/response transaction manager.
- Automatic ACK is limited to unicast DATA packets.
- Radio modulation parameters are configured internally by the driver; the public API currently exposes frequency selection but not a complete modulation configuration interface.
- Hardware verification is currently limited to the Arduino UNO test setup.

Do not use the library as the sole security mechanism for safety-critical, privacy-sensitive or access-control decisions.

---

## License

Vira_LLP is released under the **MIT License**.

You are free to use, modify and distribute the library in accordance with the terms of the license.

See the [LICENSE](LICENSE) file for details.

---

## Author and Project

**Developed by Mostafa MirMousavi**

- GitHub: [@admin3314](https://github.com/admin3314)
- YouTube: [@ViraMedar](https://youtube.com/@viramedar)
- Telegram: [viramedar](https://t.me/viramedar)
- Email: [aloneroot@gmail.com](mailto:aloneroot@gmail.com)

---

<p align="center">
  <strong>Vira_LLP</strong>
  <br>
  Lightweight LoRa Communication for Embedded Systems
  <br><br>
  <sub>Part of the ViraMedar open-source project</sub>
</p>
