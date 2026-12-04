#ifndef VIRA_CRC_H
#define VIRA_CRC_H

#include <Arduino.h>


class ViraCRC
{

public:

    static uint16_t calculate(
        uint8_t *data,
        uint16_t length
    );


};


#endif