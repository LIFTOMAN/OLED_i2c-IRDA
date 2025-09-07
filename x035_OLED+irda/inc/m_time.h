#ifndef M_TIME_H_
#define M_TIME_H_

#include <ch32x035.h>

extern "C" void TIM3_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
uint32_t millis();
uint32_t micros();
void TIM3_Init();
void TIM3_IRQHandler(void);

#endif /* M_TIME_H_ */