#include <process.h>

OLED myOLED(0x3C);

bool old_RCL = 0;
bool scr_inv = 0;

uint32_t ti_B = 0;
uint32_t ti_C = 0;
uint32_t ti_D = 0;
uint32_t ti_screen_inv = 0;

void P_R_O_C_E_S_S()
{
    irda_process();

    if ((millis() - ti_screen_inv >= 800) && scr_inv)
    {
        myOLED.invert(0); // nor
        scr_inv = false;
    }

    if (millis() - ti_B >= 500)
    {
        ti_B = millis();
        IO::ToggleOutput(B_12);
    }

    if (irda_ready)
    {
        scr_inv = true;           // for screen blink
        myOLED.invert(1);         // invert
        ti_screen_inv = millis(); // run invert timer

        myOLED.clrScr();

        myOLED.setFont(SmallFont);
        myOLED.print("iR1:", 0, 1);
        myOLED.print("iR2:", 60, 1);
        myOLED.print("iR3:", 0, 21);
        myOLED.print("iR4:", 60, 21);

        myOLED.printNumI(irda_1byte, 28, 0);
        myOLED.printNumI(irda_2byte, 90, 0);
        myOLED.printNumI(irda_3byte, 28, 21);
        myOLED.printNumI(irda_4byte, 90, 21);

        myOLED.update_32();

        irda_ready = false;
    }
}

void OLED_setup()
{
    i2c_io_init();
    Delay_Ms(100);
    myOLED.begin();
    Delay_Ms(100);
}