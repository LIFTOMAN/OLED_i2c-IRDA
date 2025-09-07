#ifndef MY_UARTS_H_
#define MY_UARTS_H_

#include <ch32x035.h>
#include <io.hpp>
#include "stdio.h"
#include "string.h"
#include "time.h"

namespace U2 // UART 2
{
    void Init(uint32_t u_speed);
    void write_byte(uint8_t _byte);
    void write_byteS(uint8_t *mass, uint8_t lenght);
    void print(char *message);
    void println(char *message);
    void printNum(uint8_t number);
}

namespace U4 // UART 4
{
    void Init(uint32_t u_speed);
    void write_byte(uint8_t _byte);
    void write_byteS(uint8_t *mass, uint8_t lenght);
    void print(char *message);
    void println(char *message);
    void printNum(uint16_t number);
}

uint16_t crc_mdb(unsigned char *data, unsigned char length);

#endif /* MY_UARTS_H_ */