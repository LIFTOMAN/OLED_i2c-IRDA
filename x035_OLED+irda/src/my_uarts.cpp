#include <my_uarts.h>

uint8_t uart_rx_bf[2048] = {0};
uint8_t uart_pntr = 0;

uint32_t ti_data = 0; // время с конца последних данных

namespace U2 // UART 2
{
    void Init(uint32_t u_speed) //
    {
        GPIO_InitTypeDef GPIO_InitStructure = {0};
        USART_InitTypeDef USART_InitStructure = {0};
        // NVIC_InitTypeDef  NVIC_InitStructure = {0};

        /* !!!__!!! chek №x RCC_APBx...(APBx...) !!!__!!! */
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
        // RCC_APB2PeriphClockCmd(RCC_AHB, ENABLE);

        /* USART2 TX-->A.2   RX-->A.3  485rw-->B.5*/

        // GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
        // GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
        // GPIO_Init(GPIOB, &GPIO_InitStructure);

        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_Init(GPIOA, &GPIO_InitStructure);

        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(GPIOA, &GPIO_InitStructure);

        USART_InitStructure.USART_BaudRate = u_speed;
        USART_InitStructure.USART_WordLength = USART_WordLength_8b;
        USART_InitStructure.USART_StopBits = USART_StopBits_1;
        USART_InitStructure.USART_Parity = USART_Parity_No;
        USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
        USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

        USART_Init(USART2, &USART_InitStructure);

        // USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

        // NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
        // NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
        // NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
        // NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        // NVIC_Init(&NVIC_InitStructure);

        USART_Cmd(USART2, ENABLE);
    }

    void write_byte(uint8_t _byte)
    {
        USART_SendData(USART2, _byte);

        /* if(!UART1_tx_busy()) */
        while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET)
            ;
    }

    void write_byteS(uint8_t *mass, uint8_t lenght)
    {
        for (int i = 0; i < lenght; i++)
        {
            USART_SendData(USART2, mass[i]);

            /* USART_FLAG_TC wait transmit complete */
            while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET)
                ;
        }
    }

    void print(char *message)
    {
        write_byteS((uint8_t *)message, strlen(message));
    }

    void println(char *message)
    {
        write_byteS((uint8_t *)message, strlen(message));
        write_byte(10); /* \n */
    }

    void printNum(uint8_t number)
    {
        char xstr[11]; // 4 млдр = 1+3*3 = 10 цифр + '\0'
        sprintf(xstr, "%d", number);
        write_byteS((uint8_t *)xstr, strlen(xstr));
    }
}

namespace U4 // UART 4
{
    void Init(uint32_t u_speed) //
    {
        GPIO_InitTypeDef GPIO_InitStructure = {0};
        USART_InitTypeDef USART_InitStructure = {0};
        // NVIC_InitTypeDef  NVIC_InitStructure = {0};

        /* !!! chek №x RCC_APBx...(APBx...) !!! */
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART4, ENABLE);

        /* USART4 TX-->B.0   RX-->B.1  485rw-->B.5*/

        // GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
        // GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
        // GPIO_Init(GPIOB, &GPIO_InitStructure);

        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_Init(GPIOB, &GPIO_InitStructure);

        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(GPIOB, &GPIO_InitStructure);

        USART_InitStructure.USART_BaudRate = u_speed;
        USART_InitStructure.USART_WordLength = USART_WordLength_8b;
        USART_InitStructure.USART_StopBits = USART_StopBits_1;
        USART_InitStructure.USART_Parity = USART_Parity_No;
        USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
        USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

        USART_Init(USART4, &USART_InitStructure);

        // USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

        // NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
        // NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
        // NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
        // NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        // NVIC_Init(&NVIC_InitStructure);

        USART_Cmd(USART4, ENABLE);
    }

    void write_byte(uint8_t _byte)
    {
        USART_SendData(USART4, _byte);

        /* if(!UART1_tx_busy()) */
        while (USART_GetFlagStatus(USART4, USART_FLAG_TXE) == RESET)
            ;
    }

    void write_byteS(uint8_t *mass, uint8_t lenght)
    {
        for (int i = 0; i < lenght; i++)
        {
            USART_SendData(USART4, mass[i]);

            /* wait transmit complete */
            // while (USART_GetFlagStatus(USART4, USART_FLAG_TC) == RESET)
            //     ;
            while (USART_GetFlagStatus(USART4, USART_FLAG_TXE) == RESET)
                ;
        }
    }

    void print(char *message)
    {
        write_byteS((uint8_t *)message, strlen(message));
    }

    void println(char *message)
    {
        write_byteS((uint8_t *)message, strlen(message));
        write_byte(10); /* \n */
    }

    void printNum(uint16_t number)
    {
        char xstr[11]; // 4 млдр = 1+3*3 = 10 цифр + '\0'
        sprintf(xstr, "%d", number);
        write_byteS((uint8_t *)xstr, strlen(xstr));
        // Delay_Ms(1);
        write_byte(0x0D); /* \r */
        write_byte(0x0A); /* \n */
    }

    // void rs485_write_byte(uint8_t _byte)
    // {
    //     IO::SetOutput(RS485_rw, 1);
    //     USART_SendData(USART1, _byte);
    //     // transmit complete
    //     while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET)
    //         ;
    //     IO::SetOutput(RS485_rw, 0);
    // }

    // void rs485_write_byteS(uint8_t *mass, uint8_t lenght)
    // {
    //     IO::SetOutput(RS485_rw, 1);
    //     for (int i = 0; i < lenght; i++)
    //     {
    //         USART_SendData(USART1, mass[i]);
    //         // transmit complete
    //         while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET)
    //             ;
    //     }
    //     IO::SetOutput(RS485_rw, 0);
    // }

    // void rs485_print(char *message)
    // {
    //     rs485_write_byteS((uint8_t *)message, strlen(message));
    // }

    // void rs485_println(char *message)
    // {
    //     rs485_write_byteS((uint8_t *)message, strlen(message));
    //     rs485_write_byte(10); /* \n */
    // }

    // void rs485_printNum(uint8_t number)
    // {
    //     char xstr[11]; // 4 млдр = 1+3*3 = 10 цифр + '\0'
    //     sprintf(xstr, "%d", number);
    //     rs485_write_byteS((uint8_t *)xstr, strlen(xstr));
    // }
}

uint16_t crc_mdb(unsigned char *data, unsigned char length)
{
    int j;
    uint16_t reg_crc = 0xffff;
    while (length--)
    {
        reg_crc ^= *data++;
        for (j = 0; j < 8; j++)
        {
            if (reg_crc & 0x01) /* LSB(b0)=1 */
            {
                reg_crc = (reg_crc >> 1) ^ 0xA001;
            }
            else
            {
                reg_crc = reg_crc >> 1;
            }
        }
    }
    return reg_crc;
}
