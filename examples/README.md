# Vira_LLP Examples

All examples use the SX1278 RA-01 module at 433 MHz and the following example pin assignment:

- NSS / CS: D10
- RESET: D9
- DIO0: D2
- SPI: Arduino hardware SPI pins

Change the pin assignment and frequency in both sketches when your hardware differs.

## 01_Basic

A minimal text-message example using the simple API:

- `BasicTransmitter`: sends a text message to node 2 every three seconds.
- `BasicReceiver`: receives text messages and displays sender, RSSI, and SNR.

The receiver automatically sends an ACK for unicast `LLP_DATA` packets. The basic transmitter only reports whether the radio transmission succeeded; it does not wait for or verify the ACK.

## 02_Advanced

A packet-level example using `ViraPacket`:

- `AdvancedTransmitter`: sends `LLP_DATA`, checks the ACK against the packet ID and session ID, and retries up to three times.
- `AdvancedReceiver`: displays packet fields, payload, CRC status, RSSI, and SNR.

The library automatically sends ACKs for unicast `LLP_DATA` packets. Broadcast packets do not receive ACKs. Both nodes must use the same Vira_LLP protocol version.

## Uploading

Upload the transmitter sketch to one board and the matching receiver sketch to the other board. Set the node IDs consistently: transmitter ID 1 and receiver ID 2 in these examples. Open Serial Monitor at 9600 baud.
