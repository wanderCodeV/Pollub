#include <targets/AT91SAM7.h>
#include "pcf8833u8_lcd.h"

#define LCD_BACKLIGHT PIOB_SODR_P20
#define AUDIO_OUT PIOB_SODR_P19
#define SW_1 PIOB_SODR_P24
#define SW_2 PIOB_SODR_P25

#define JOY_UP PIOA_SODR_P9
#define JOY_ENTER PIOA_SODR_P15
#define JOY_LEFT PIOA_SODR_P7
#define JOY_DOWN PIOA_SODR_P8
#define JOY_RIGHT PIOA_SODR_P14

void delay(int n) __attribute__((section(".fast")));
void delay(int n)
{
    volatile int i;
    for (i = 3000 * n; i > 0; i--)
        __asm__("nop");
}

int main()
{
    PMC_PCER = PMC_PCER_PIOA | PMC_PCER_PIOB;

    PIOB_OER = LCD_BACKLIGHT | AUDIO_OUT;
    PIOB_PER = LCD_BACKLIGHT | AUDIO_OUT | SW_1 | SW_2;
    PIOB_ODR = SW_1 | SW_2;

    PIOA_PER = JOY_UP | JOY_DOWN | JOY_LEFT | JOY_RIGHT | JOY_ENTER;
    PIOA_ODR = JOY_UP | JOY_DOWN | JOY_LEFT | JOY_RIGHT | JOY_ENTER;

    InitLCD();
    LCDSettings();
    LCDClearScreen();
    PIOB_SODR |= LCD_BACKLIGHT;

    LCDSetRect(0,0,131,131, FILL,BLACK);
    while (1)
    {
        if ((PIOA_PDSR & JOY_UP) == 0)
        {
            LCDSetRect(0,0,131,131, FILL,BLACK);
            LCDPutStr("UP", 15, 55, LARGE, RED, BLACK);
            delay(100);
        }
        if ((PIOA_PDSR & JOY_DOWN) == 0)
        {
            LCDSetRect(0,0,131,131, FILL,BLACK);
            LCDPutStr("DOWN",105, 45, LARGE, BLUE, BLACK);
            delay(100);
        }
        if ((PIOA_PDSR & JOY_LEFT) == 0)
        {
            LCDSetRect(0,0,131,131, FILL,BLACK);
            LCDPutStr("LEFT", 55, 10, LARGE, GREEN, BLACK);
            delay(100);
        }
        if ((PIOA_PDSR & JOY_RIGHT) == 0)
        {
            LCDSetRect(0,0,131,131, FILL,BLACK);
            LCDPutStr("RIGHT", 55, 80, LARGE, YELLOW, BLACK);
            delay(100);
        }
        if ((PIOA_PDSR & JOY_ENTER) == 0)
        {
            LCDSetRect(0,0,131,131, FILL,BLACK);
            LCDPutStr("ENTER", 55, 45, LARGE, WHITE, BLACK);
            delay(100);
        }
        if ((PIOB_PDSR & SW_1) == 0)
        {
            LCDSetRect(0,0,131,131, FILL,BLACK);
            LCDPutStr("SW1", 105, 10, LARGE, PINK, BLACK);
            PIOB_SODR |= AUDIO_OUT;
            delay(1);
            PIOB_CODR |= AUDIO_OUT;
            delay(1);
        }
        if ((PIOB_PDSR & SW_2) == 0)
        {
            LCDSetRect(0,0,131,131, FILL,BLACK);
            LCDPutStr("SW2", 105, 95, LARGE, BROWN, BLACK);
            PIOB_SODR |= AUDIO_OUT;
            delay(5);
            PIOB_CODR |= AUDIO_OUT;
            delay(5);
        }
    }

    return 0;
}
