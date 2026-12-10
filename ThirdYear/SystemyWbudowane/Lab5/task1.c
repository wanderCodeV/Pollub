// Adresowanie bezpośrednie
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
    volatile unsigned int *PIO_PER;
    volatile unsigned int *PIO_OER;
    volatile unsigned int *PIO_ODR;
    volatile unsigned int *PIO_SODR;
    volatile unsigned int *PIO_CODR;
    volatile unsigned int *PIO_PDSR;

    PIO_PER = (volatile unsigned int*)0xFFFFF600;
    PIO_OER = (volatile unsigned int*)0xFFFFF610;
    PIO_ODR = (volatile unsigned int*)0xFFFFF614;
    PIO_SODR = (volatile unsigned int*)0xFFFFF630;
    PIO_CODR = (volatile unsigned int*)0xFFFFF634;
    PIO_PDSR = (volatile unsigned int*)0xFFFFF63C;

    PMC_PCER = PMC_PCER_PIOB;

    *PIO_PER = LCD_BACKLIGHT | AUDIO_OUT | SW_1 | SW_2;
    *PIO_OER = LCD_BACKLIGHT | AUDIO_OUT;
    *PIO_ODR = SW_1 | SW_2;

    InitLCD();
    LCDSettings();
    LCDClearScreen();

    LCDPutStr("TEST",20,20,LARGE,WHITE,BLACK);

    while(1)
    {
        if ((*PIO_PDSR & SW_1) == 0)
        {
            *PIO_SODR = LCD_BACKLIGHT;
            *PIO_SODR = AUDIO_OUT;

            delay(1);

            *PIO_CODR = AUDIO_OUT;

            delay(1);
        }

        if ((*PIO_PDSR & SW_2) == 0)
        {
            *PIO_CODR = LCD_BACKLIGHT;
            *PIO_SODR = AUDIO_OUT;

            delay(5);

            *PIO_CODR = AUDIO_OUT;

            delay(5);
        }
    }

    return 0;
}
