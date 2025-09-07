#ifndef SOFT_I2C_H_
#define SOFT_I2C_H_

#include <io.hpp>
#include "ch32x035.h"
#include "ch32x035_gpio.h"

/* IO.hpp defines tutorial (lift)
#define SCL GPIOB, GPIO_Pin_6
#define SDA GPIOB, GPIO_Pin_7
*/

void i2c_io_init();
void i2_start(uint8_t adres);
void i2_end();
void i2_wr_byte(uint8_t byte);
void i2_wr_Cmd(uint8_t cmd);
void i2_wr_Data(uint8_t data, uint16_t lengh);

#endif /* SOFT_I2C_H_ */