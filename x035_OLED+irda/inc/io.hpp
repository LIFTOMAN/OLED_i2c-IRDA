#ifndef IO_HPP_
#define IO_HPP_

// ВНИМАНИЕ!!! ПОМАНЯТЬ НА СВОЙ МК
#include "ch32x035_gpio.h"

#define SCL GPIOA, GPIO_Pin_6
#define SDA GPIOA, GPIO_Pin_5

#define B_12 GPIOB, GPIO_Pin_12
// #define STEP_x GPIOB, GPIO_Pin_0
// #define DIR_x GPIOB, GPIO_Pin_1
#define irda_plus GPIOC, GPIO_Pin_14

class IO
{
public:
   static bool GetInput(GPIO_TypeDef *const GPIOx, const uint16_t GPIO_Pin)
   {
      return GPIO_ReadInputDataBit(GPIOx, GPIO_Pin) == Bit_SET;
   }

   static void SetOutput(GPIO_TypeDef *const GPIOx, const uint16_t GPIO_Pin, const bool PinState)
   {
      GPIO_WriteBit(GPIOx, GPIO_Pin, PinState ? Bit_SET : Bit_RESET);
   }

   static bool GetOutput(GPIO_TypeDef *const GPIOx, const uint16_t GPIO_Pin)
   {
      return GetInput(GPIOx, GPIO_Pin);
   }

   static void ToggleOutput(GPIO_TypeDef *const GPIOx, const uint16_t GPIO_Pin)
   {
      GPIO_WriteBit(GPIOx, GPIO_Pin, GetOutput(GPIOx, GPIO_Pin) ? Bit_RESET : Bit_SET);
   }
};

/*
//заполнить
#define INPUT01
#define INPUT02

#define RS485_TX1
#define RS485_RX1
#define RS485_CONTROL1

//ПРИМЕРЫ:

//запись
IO::SetOutput(A_11, 1);
IO::SetOutput(A_12, 0);

//чтение
bool x = IO::GetInput(A_11);
*/

#endif /* IO_HPP_ */