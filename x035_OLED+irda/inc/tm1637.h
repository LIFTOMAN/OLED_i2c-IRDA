/*
 * tm1637.h
 *
 *  Created on: 29 сент. 2019 г.
 *      Author: dima
 */
#include "stdio.h"
#include <ch32x035.h>
#include <debug.h>

#ifndef TM1637_H_
#define TM1637_H_

#define CLK_HIGH	(GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET))//A1
#define CLK_LOW		(GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET))

#define DIO_HIGH	(GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET))//A2
#define DIO_LOW		(GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET))

#define DIO_READ	(0)

#define ADDR_AUTO  0x40
#define ADDR_FIXED 0x44

#define STARTADDR  0xc0

void writeByte(int8_t wr_data);//write 8bit data to tm1637
void start(void);//send start bits
void stop(void); //send stop bits
void display_mass(int8_t DispData[]);
void display(uint8_t BitAddr,int8_t DispData);
void clearDisplay(void);
void set_brightness(uint8_t brightness); //To take effect the next time it displays.
void point(uint8_t cmd); //whether to light the clock point ":".To take effect the next time it displays.
void coding_mass(int8_t DispData[]);
int8_t coding(int8_t DispData);

#endif /* TM1637_H_ */
