// Adresowanie z wykorzystaniem adresu bazowego
#include <targets/AT91SAM7.h>
#include "lcd.h"

#define LCD_BACKLIGHT PIOB_SODR_P20
#define AUDIO_OUT PIOB_SODR_P19
#define SW_1 PIOB_SODR_P24
#define SW_2 PIOB_SODR_P25

__attribute__ ((section(".fast")))
void delay(int n)
{
    volatile int i;

    for(i = 3000*n; i > 0; i--)
        __asm__("nop");
}

int main()
{
    volatile unsigned int *pPio;

    pPio = (volatile unsigned int*)0xFFFFF600;

    PMC_PCER = PMC_PCER_PIOB;

    pPio[0] = LCD_BACKLIGHT | AUDIO_OUT | SW_1 | SW_2;
    pPio[4] = LCD_BACKLIGHT | AUDIO_OUT;
    pPio[5] = SW_1 | SW_2;

    InitLCD();
    LCDSettings();
    LCDClearScreen();

    LCDPutStr("TEST",20,20,LARGE,WHITE,BLACK);

    while(1)
    {
        if ((pPio[15] & SW_1) == 0)
        {
            pPio[12] = LCD_BACKLIGHT;
            pPio[12] = AUDIO_OUT;

            delay(1);

            pPio[13] = AUDIO_OUT;

            delay(1);
        }

        if ((pPio[15] & SW_2) == 0)
        {
            pPio[13] = LCD_BACKLIGHT;
            pPio[12] = AUDIO_OUT;

            delay(5);

            pPio[13] = AUDIO_OUT;

            delay(5);
        }
    }

    return 0;
}
