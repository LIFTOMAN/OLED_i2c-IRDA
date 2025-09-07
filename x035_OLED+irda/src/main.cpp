#include <ch32x035.h>
#include <debug.h>
#include <io.hpp>

#include <tm1637.h>
// #include <GyverSegment.h>
#include <my_uarts.h>
#include <m_irda.h>
#include <math.h>
#include <process.h>

#include <OLED_I2C.h>
#include <soft_i2c.h>

///////////////////////////////////

extern "C" void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
extern "C" void HardFault_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
// extern "C" void TIM1_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
extern "C" void TIM2_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

void GPIO_Init()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_12 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    //== INPUTS PORT_B ==//
    // GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    // GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void TIM1_Init(u16 arr, u16 psc)
{
    TIM_TimeBaseInitTypeDef TIMBase_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

    TIMBase_InitStruct.TIM_Period = 0xFFFF;
    TIMBase_InitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIMBase_InitStruct.TIM_Prescaler = 0xFFFF;
    TIMBase_InitStruct.TIM_RepetitionCounter = 0;
    TIMBase_InitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM1, &TIMBase_InitStruct);

    TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);

    //////////////////////////////////TIM2_IRQn

    // NVIC_InitStruct.NVIC_IRQChannel = 0xA4;
    // NVIC_InitStruct.NVIC_IRQChannel = TIM1_TRG_COM_IRQn;//nw
    // NVIC_InitStruct.NVIC_IRQChannel = TIM1_CC_IRQn;//nw
    // NVIC_InitStruct.NVIC_IRQChannel = TIM1_BRK_IRQn;//nw
    NVIC_InitStruct.NVIC_IRQChannel = TIM1_UP_IRQn; // zvs
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    TIM_Cmd(TIM1, ENABLE);
}

void TIM2_Init()
{
    TIM_TimeBaseInitTypeDef TIMBase_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    /* SYSCLK_FREQ_96MHz_HSI tim=1kHz */
    TIMBase_InitStruct.TIM_Period = 65530;
    TIMBase_InitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIMBase_InitStruct.TIM_Prescaler = 4799;
    TIMBase_InitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM2, &TIMBase_InitStruct);

    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    NVIC_InitStruct.NVIC_IRQChannel = TIM2_TRG_COM_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    TIM_Cmd(TIM2, ENABLE);
}

void MAIN_SETUP()
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

    __disable_irq();

    SystemCoreClockUpdate();
    Delay_Init();
    GPIO_Init();
    // TIM2_Init(); // stepper motor
    TIM3_Init(); // millis() micros()
    // U2::Init(9600);
    // U4::Init(9600);
    IO::ToggleOutput(B_12);
    EXTI_15_IRQ_Init();
    IO::SetOutput(irda_plus, true);

    __enable_irq();

    // set_brightness(5); // 0 - 7 яркость
    // clearDisplay();    // очистка дисплея

    OLED_setup();

    // myOLED.clrScr();
    // myOLED.drawBitmap(0, 0, (uint8_t *)logo_bmp, 16, 16);
    // myOLED.update();
}

int main(void)
{
    MAIN_SETUP();

    while (1)
    {
        P_R_O_C_E_S_S();
    }
}

void TIM2_IRQHandler(void)
{
    /*motor_timer 10kHz*/
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        // IO::ToggleOutput(STEP_x);

        // M1.tick();
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update); //
    }
}

void NMI_Handler(void)
{
}

void HardFault_Handler(void)
{
    while (1)
    {
    }
}
