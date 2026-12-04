#ifndef VIRA_RADIO_H
#define VIRA_RADIO_H


#include <Arduino.h>


class ViraRadio
{

public:

    virtual bool begin(
        long frequency
    );


    virtual bool send(
        uint8_t *data,
        uint8_t length
    );


    virtual uint8_t receive(
        uint8_t *data
    );


};


#endif