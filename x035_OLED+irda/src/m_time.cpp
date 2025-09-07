#include <m_time.h>

uint32_t _millis = 0;
uint32_t _micros = 0;
uint16_t _mic_mil = 0;

extern "C" void TIM3_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

uint32_t millis()
{
    return _millis;
}

uint32_t micros()
{
    return _micros;
}

void TIM3_Init()
{
    TIM_TimeBaseInitTypeDef TIMBase_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    TIMBase_InitStruct.TIM_Period = 30; // 15 190
    TIMBase_InitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIMBase_InitStruct.TIM_Prescaler = 1; // 500
    TIMBase_InitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM3, &TIMBase_InitStruct);

    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);

    NVIC_InitStruct.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    TIM_Cmd(TIM3, ENABLE);
}

void TIM3_IRQHandler(void)
{
    /* 1mks_timer */
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) == SET)
    {
        _micros++;
        _mic_mil++;
        if (_mic_mil > 258) // 999 norm mk
        {
            _mic_mil = 0;
            _millis++;
        }

        TIM_ClearITPendingBit(TIM3, TIM_IT_Update); //
    }
}