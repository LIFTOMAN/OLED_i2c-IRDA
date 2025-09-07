#ifndef M_IRDA_H_
#define M_IRDA_H_

#include <ch32x035.h>
#include <m_time.h>
#include <my_uarts.h>

void EXTI_15_IRQ_Init();
// void EXTI15_8_IRQHandler(void);

/*********************************************************************
 * @fn      irda_handler
 *
 * @brief   Выполняем действия в зависимости от пришедших данных
 *
 * @return  none
 */
void irda_handler();

/*********************************************************************
 * @fn      irda
 *
 * @brief   преобразуем данные с пульта в байты
 *
 * @return  none
 */
void irda_process();

#endif /* M_IRDA_H_ */