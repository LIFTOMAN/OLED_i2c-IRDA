#include <soft_i2c.h>
uint8_t i2_DLY = 0; // 1-ok

void i2c_io_init()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // GPIO_Mode_Out_OD;!!!
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

void i2_start(uint8_t adres)
{
    uint8_t i2_adr = adres;
    uint8_t maska = 0x00;

    IO::SetOutput(SDA, true);
    IO::SetOutput(SCL, true);
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;
    IO::SetOutput(SDA, false);

    ///////////////

    for (int i = 7; i >= 0; i--)
    {
        if (i == 7)
            maska = 0x80;
        if (i == 6)
            maska = 0x40;
        if (i == 5)
            maska = 0x20;
        if (i == 4)
            maska = 0x10;
        if (i == 3)
            maska = 0x08;
        if (i == 2)
            maska = 0x04;
        if (i == 1)
            maska = 0x02;
        if (i == 0)
            maska = 0x01;

        // wait center unpulse
        for (volatile uint8_t i = 0; i < i2_DLY; i++)
            ;

        // set data bit
        bool bit = (i2_adr & maska) >> (i - 1);
        IO::SetOutput(SDA, bit);
        for (volatile uint8_t i = 0; i < i2_DLY; i++)
            ;

        // pulse
        IO::SetOutput(SCL, true);
        for (volatile uint8_t i = 0; i < (i2_DLY * 2); i++)
            ;

        // unpulse
        IO::SetOutput(SCL, false);
    }

    //                                           write = 0

    // wait center unpulse
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;

    // set data bit
    IO::SetOutput(SDA, false);
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;

    // pulse
    IO::SetOutput(SCL, true);
    for (volatile uint8_t i = 0; i < (i2_DLY * 2); i++)
        ;

    // unpulse
    IO::SetOutput(SCL, false);

    //                                       NACK

    // wait center unpulse
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;

    // set data bit
    IO::SetOutput(SDA, true);
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;

    // pulse
    IO::SetOutput(SCL, true);
    for (volatile uint8_t i = 0; i < (i2_DLY * 2); i++)
        ;

    // unpulse
    IO::SetOutput(SCL, false);

    for (volatile uint8_t i = 0; i < (i2_DLY * 3); i++)
        ;
}

void i2_end()
{
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;

    IO::SetOutput(SDA, false);
    IO::SetOutput(SCL, true);
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;
    IO::SetOutput(SDA, true);
}

void i2_wr_byte(uint8_t byte)
{
    uint8_t i2_byte = byte;
    uint8_t maska = 0x00;

    for (int i = 8; i > 0; i--)
    {
        if (i == 8)
            maska = 0x80;
        if (i == 7)
            maska = 0x40;
        if (i == 6)
            maska = 0x20;
        if (i == 5)
            maska = 0x10;
        if (i == 4)
            maska = 0x08;
        if (i == 3)
            maska = 0x04;
        if (i == 2)
            maska = 0x02;
        if (i == 1)
            maska = 0x01;

        // wait center unpulse
        for (volatile uint8_t i = 0; i < i2_DLY; i++)
            ;

        // set data bit
        bool bit = (i2_byte & maska) >> (i - 1);
        IO::SetOutput(SDA, bit);
        for (volatile uint8_t i = 0; i < i2_DLY; i++)
            ;

        // pulse
        IO::SetOutput(SCL, true);
        for (volatile uint8_t i = 0; i < (i2_DLY * 2); i++)
            ;

        // unpulse
        IO::SetOutput(SCL, false);
    }

    //                                       NACK

    // wait center unpulse
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;

    // set data bit
    IO::SetOutput(SDA, true);
    for (volatile uint8_t i = 0; i < i2_DLY; i++)
        ;

    // pulse
    IO::SetOutput(SCL, true);
    for (volatile uint8_t i = 0; i < (i2_DLY * 2); i++)
        ;

    // unpulse
    IO::SetOutput(SCL, false);

    for (volatile uint8_t i = 0; i < (i2_DLY * 3); i++)
        ;
}

void i2_wr_Cmd(uint8_t cmd)
{
    i2_wr_byte(0x00);
    i2_wr_byte(cmd);
}

void i2_wr_Data(uint8_t data, uint16_t lengh)
{
    i2_wr_byte(0x40);
    i2_wr_byte(data);
}
