
#include "ViraSX1278.h"

#define MODE_LONG_RANGE_MODE 0x80

#define MODE_SLEEP           0x00
#define MODE_STDBY           0x01
#define MODE_TX              0x03
#define MODE_RX_CONTINUOUS   0x05

#define VIRA_SPI_SPEED       100000UL
#define VIRA_RX_BUFFER_SIZE  64


ViraSX1278::ViraSX1278()
{
    cs = 255;
    rst = 255;
    dio0 = 255;
    frequency = 0;
}


void ViraSX1278::setPins(
    uint8_t csPin,
    uint8_t resetPin,
    uint8_t dioPin
)
{
    cs = csPin;
    rst = resetPin;
    dio0 = dioPin;
}


void ViraSX1278::writeRegister(
    uint8_t reg,
    uint8_t value
)
{
    digitalWrite(cs, LOW);

    SPI.transfer(reg | 0x80);
    SPI.transfer(value);

    digitalWrite(cs, HIGH);
}


uint8_t ViraSX1278::readRegister(uint8_t reg)
{
    digitalWrite(cs, LOW);

    SPI.transfer(reg & 0x7F);
    uint8_t value = SPI.transfer(0x00);

    digitalWrite(cs, HIGH);

    return value;
}


void ViraSX1278::reset()
{
    digitalWrite(rst, LOW);
    delay(10);

    digitalWrite(rst, HIGH);
    delay(10);
}


bool ViraSX1278::begin(long frequency)
{
    this->frequency = frequency;

    if (cs == 255 || rst == 255 || dio0 == 255)
    {
        return false;
    }

    pinMode(cs, OUTPUT);
    pinMode(rst, OUTPUT);
    pinMode(dio0, INPUT);

    digitalWrite(cs, HIGH);

    SPI.begin();

    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    reset();

    setMode(MODE_SLEEP);
    delay(10);

    uint8_t version = readRegister(REG_VERSION);

    if (version != 0x12)
    {
        SPI.endTransaction();
        return false;
    }

    setFrequency(frequency);

    writeRegister(REG_MODEM_CONFIG_1, 0x72);
    writeRegister(REG_MODEM_CONFIG_2, 0x74);
    writeRegister(REG_MODEM_CONFIG_3, 0x04);
    writeRegister(REG_PREAMBLE_MSB, 0x00);
    writeRegister(REG_PREAMBLE_LSB, 0x08);
    writeRegister(REG_SYNC_WORD, 0x12);
    setMode(MODE_STDBY);
    writeRegister(REG_PA_CONFIG, 0x8F);
    writeRegister(REG_FIFO_TX_BASE_ADDR, 0x00);
    writeRegister(REG_FIFO_RX_BASE_ADDR, 0x00);
    writeRegister(REG_IRQ_FLAGS, 0xFF);

    SPI.endTransaction();

    return true;
}


bool ViraSX1278::send(
    uint8_t *data,
    uint8_t length
)
{
    if (data == NULL || length == 0)
    {
        return false;
    }

    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    setMode(MODE_STDBY);

    writeRegister(REG_FIFO_ADDR_PTR, 0x00);

    for (uint8_t i = 0; i < length; i++)
    {
        writeRegister(REG_FIFO, data[i]);
    }


    writeRegister(REG_PAYLOAD_LENGTH, length);
    writeRegister(REG_IRQ_FLAGS, 0xFF);

    setMode(MODE_TX);

    unsigned long start = millis();

    while ((readRegister(REG_IRQ_FLAGS) & IRQ_TX_DONE_MASK) == 0)
    {
        if ((unsigned long)(millis() - start) >= 5000UL)
        {

            setMode(MODE_STDBY);
            writeRegister(REG_IRQ_FLAGS, 0xFF);

            SPI.endTransaction();


            return false;
        }
    }

    writeRegister(REG_IRQ_FLAGS, 0xFF);

    setMode(MODE_STDBY);

    SPI.endTransaction();


    delay(20);

    return true;
}


void ViraSX1278::setMode(uint8_t mode)
{
    writeRegister(
        REG_OP_MODE,
        MODE_LONG_RANGE_MODE | mode
    );
}


void ViraSX1278::setFrequency(long frequency)
{
    uint64_t frf =
        ((uint64_t)frequency << 19) / 32000000ULL;

    writeRegister(REG_FRF_MSB, (uint8_t)(frf >> 16));
    writeRegister(REG_FRF_MID, (uint8_t)(frf >> 8));
    writeRegister(REG_FRF_LSB, (uint8_t)frf);
}


bool ViraSX1278::available()
{
    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    uint8_t irq = readRegister(REG_IRQ_FLAGS);

    if (irq & IRQ_PAYLOAD_CRC_ERROR)
    {
        writeRegister(REG_IRQ_FLAGS, 0xFF);

        SPI.endTransaction();

        return false;
    }

    bool ready = (irq & IRQ_RX_DONE_MASK) != 0;

    SPI.endTransaction();

    return ready;
}


uint8_t ViraSX1278::receive(uint8_t *buffer)
{
    if (buffer == NULL)
    {
        return 0;
    }

    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    uint8_t length = readRegister(REG_RX_NB_BYTES);

    if (length == 0 || length > VIRA_RX_BUFFER_SIZE)
    {
        writeRegister(REG_IRQ_FLAGS, 0xFF);

        SPI.endTransaction();

        return 0;
    }

    uint8_t currentAddr =
        readRegister(REG_FIFO_RX_CURRENT_ADDR);

    writeRegister(REG_FIFO_ADDR_PTR, currentAddr);

    for (uint8_t i = 0; i < length; i++)
    {
        buffer[i] = readRegister(REG_FIFO);
    }

    writeRegister(REG_IRQ_FLAGS, 0xFF);

    SPI.endTransaction();

    return length;
}


void ViraSX1278::setReceiver(bool enable)
{
    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    writeRegister(REG_IRQ_FLAGS, 0xFF);

    if (enable)
    {
        writeRegister(REG_FIFO_ADDR_PTR, 0x00);

        setMode(MODE_RX_CONTINUOUS);

        //uint8_t opmode = readRegister(REG_OP_MODE);

        SPI.endTransaction();


        return;
    }

    setMode(MODE_STDBY);

    SPI.endTransaction();
}


int16_t ViraSX1278::getRSSI()
{
    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    uint8_t value = readRegister(REG_PKT_RSSI_VALUE);

    SPI.endTransaction();


    if (frequency < 525000000L)
    {
        return -164 + value;
    }

    return -157 + value;
}


int8_t ViraSX1278::getSNR()
{
    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    int8_t value = (int8_t)readRegister(REG_PKT_SNR_VALUE);

    SPI.endTransaction();

    return value / 4;
}


uint8_t ViraSX1278::getMode()
{
    SPI.beginTransaction(
        SPISettings(VIRA_SPI_SPEED, MSBFIRST, SPI_MODE0)
    );

    uint8_t mode = readRegister(REG_OP_MODE);

    SPI.endTransaction();

    return mode;
}
