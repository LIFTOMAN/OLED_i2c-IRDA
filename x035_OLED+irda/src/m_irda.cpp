#include <m_irda.h>

unsigned long ti_mks_IRDA = 0;
unsigned long ti_mls_IRDA = 0;
unsigned long old_ti = 0;

bool irda_final[35];
uint16_t irda_debug[40];

uint8_t irda_1byte = 0;
uint8_t irda_2byte = 0;
uint8_t irda_3byte = 0;
uint8_t irda_4byte = 0;

volatile uint8_t irda_counter = 0;
bool irda_ready = false;

extern "C" void EXTI15_8_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

void EXTI_15_IRQ_Init()
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    EXTI_InitTypeDef EXTI_InitStructure = {0};
    NVIC_InitTypeDef NVIC_InitStructure = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* GPIOD ----> EXTI_Line0 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource15);
    EXTI_InitStructure.EXTI_Line = EXTI_Line15;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    // EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
    // EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    // NVIC_InitStructure.NVIC_IRQChannel = EXTI7_0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_8_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

void EXTI15_8_IRQHandler(void)
{
    if (irda_counter < 34) // 34
    {
        old_ti = ti_mks_IRDA;
        ti_mks_IRDA = micros(); // bit timer
        ti_mls_IRDA = millis(); // end frame timer

        irda_debug[irda_counter] = ti_mks_IRDA - old_ti;

        if (irda_debug[irda_counter] > 436) // bad micros // old var=1700
            irda_final[irda_counter] = 1;
        else
            irda_final[irda_counter] = 0;

        irda_counter++;
    }

    EXTI_ClearITPendingBit(EXTI_Line15);
}

/*********************************************************************
 * @fn      irda_handler
 *
 * @brief   Выполняем действия в зависимости от пришедших данных
 *
 * @return  none
 */
void irda_handler()
{

    // U4::print("ir1:");
    // U4::printNum(irda_1byte);
    // U4::print(" ir2:");
    // U4::printNum(irda_2byte);
    // U4::print(" ir3:");
    // U4::printNum(irda_3byte);
    // U4::print(" ir4:");
    // U4::printNum(irda_4byte);
    // U4::println(" ");

    irda_ready = true;
}

/*********************************************************************
 * @fn      irda
 *
 * @brief   преобразуем данные с пульта в байты
 *
 * @return  none
 */
void irda_process()
{
    if ((millis() - ti_mls_IRDA > 1000))
        irda_counter = 0;

    if (((millis() - ti_mls_IRDA > 20)) && irda_counter > 32)
    {
        irda_1byte = 0;
        for (int i = 1; i < 9; i++)
        {
            irda_1byte = (irda_1byte << 1) | irda_final[i];
        }

        irda_2byte = 0;
        for (int i = 9; i < 17; i++)
        {
            irda_2byte = (irda_2byte << 1) | irda_final[i];
        }

        irda_3byte = 0;
        for (int i = 17; i < 25; i++)
        {
            irda_3byte = (irda_3byte << 1) | irda_final[i];
        }

        irda_4byte = 0;
        for (int i = 25; i < 33; i++)
        {
            irda_4byte = (irda_4byte << 1) | irda_final[i];
        }

        irda_handler();

        for (int i = 0; i < 35; i++)
        {
            irda_final[i] = 0;
        }

        irda_counter = 0;
    }
}
