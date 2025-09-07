#ifndef PROCESS_H_
#define PROCESS_H_

#include <ch32x035.h>
#include <m_time.h>
#include <m_irda.h>
#include <debug.h>

////////////////////////////////////
#include <OLED_I2C.h>
#include <soft_i2c.h>
#include <def_fonts.h>

extern uint8_t SmallFont[];
extern uint8_t RmFont[];
extern uint8_t BigNumbers[];
////////////////////////////////////

extern bool irda_ready;
extern uint8_t irda_1byte;
extern uint8_t irda_2byte;
extern uint8_t irda_3byte;
extern uint8_t irda_4byte;

void P_R_O_C_E_S_S();
void OLED_setup();

#endif /* PROCESS_H_ */