#ifndef VIRA_SX1278_H
#define VIRA_SX1278_H


#include <Arduino.h>
#include <SPI.h>


#define REG_FIFO                 0x00
#define REG_OP_MODE              0x01
#define REG_FRF_MSB              0x06
#define REG_FRF_MID              0x07
#define REG_FRF_LSB              0x08
#define REG_PA_CONFIG            0x09
#define REG_FIFO_ADDR_PTR        0x0D
#define REG_FIFO_TX_BASE_ADDR    0x0E
#define REG_FIFO_RX_BASE_ADDR    0x0F
#define REG_IRQ_FLAGS            0x12

#define REG_PKT_SNR_VALUE        0x19

#define REG_MODEM_CONFIG_1       0x1D
#define REG_MODEM_CONFIG_2       0x1E
#define REG_VERSION              0x42
#define MODE_LONG_RANGE_MODE     0x80

#define MODE_SLEEP               0x00
#define MODE_STDBY               0x01
#define MODE_TX                  0x03
#define MODE_RX_CONTINUOUS       0x05

#define IRQ_TX_DONE_MASK         0x08
#define IRQ_RX_DONE_MASK         0x40
#define IRQ_PAYLOAD_CRC_ERROR    0x20

#define REG_RX_NB_BYTES          0x13
#define REG_PKT_RSSI_VALUE       0x1A
#define REG_PAYLOAD_LENGTH       0x22
#define REG_FIFO_RX_CURRENT_ADDR 0x10
#define REG_DIO_MAPPING_1        0x40

#define REG_IRQ_FLAGS_MASK       0x11


#define REG_MODEM_CONFIG_3      0x26
#define REG_PREAMBLE_MSB        0x20
#define REG_PREAMBLE_LSB        0x21
#define REG_SYNC_WORD           0x39

#define MODE_RX_SINGLE          0x06





class ViraSX1278
{


private:

    uint8_t cs;
    uint8_t rst;
    uint8_t dio0;


    void reset();


    void writeRegister(
        uint8_t reg,
        uint8_t value
    );


    uint8_t readRegister(
        uint8_t reg
    );


    void setFrequency(
        long frequency
    );

    void setMode(
        uint8_t mode
    );

    long frequency;
    void waitTxDone();



public:


    ViraSX1278();


    void setPins(
        uint8_t csPin,
        uint8_t rstPin,
        uint8_t dioPin
    );


    bool begin(
        long frequency
    );

    bool send(
        uint8_t *data,
        uint8_t length
    );


    bool available();

    uint8_t receive(
        uint8_t *buffer
    );

    void setReceiver(
        bool enable
    );

    int16_t getRSSI();
    int8_t getSNR();
    uint8_t getMode();
    
};



#endif