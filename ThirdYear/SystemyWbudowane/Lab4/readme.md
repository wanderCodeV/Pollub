# Zadanie 6.1

Zmodyfikuj podany przykład programu zmieniając funkcje pomiędzy przyciskami SW1 i SW2. Następnie skompiluj program. Uruchom i przetestuj na dołączonym zestawie uruchomieniowym.

Wykonaj odpowiednie symulacje działania programu w trybie krokowym oraz ciągłym.

**Kod przykładowy z instrukcji:**

```c
#include <targets/AT91SAM7.h>

void delay (int n) __attribute__ ((section(".fast"))); // prototyp proc. opoznienia, uruchamiaj w RAM

void delay(int n) // procedura opoznienia
{
    volatile int i;
    for(i=3000*n;i>0;i--)
    {
        asm ("nop");
    }
}

int main()
{
    PMC_PCER=PMC_PCER_PIOB; // wlaczenie urzadzenia we/wy PIOB
    PIOB_OER=LCD_BACKLIGHT | AUDIO_OUT; // OUTPUT ENABLE
    PIOB_PER=LCD_BACKLIGHT | AUDIO_OUT; // PIO ENABLE

    InitLCD();     // inicjalizacja LCD
    LCDSettings(); // ustawienie LCD
    LCDClearScreen();
    //LCDWrite130x130bmp(); // wyswietlenie BMP
    LCDPutStr("TEST",20,20, LARGE, WHITE, BLACK);

    while (1)
    {
        if ((PIOB_PDSR & SW_1)==0)
        {
            PIOB_SODR|=LCD_BACKLIGHT; // ustawienie 1
            PIOB_SODR|=AUDIO_OUT;
            delay(1);
            PIOB_CODR|=AUDIO_OUT;
            delay(1);
        }
        if ((PIOB_PDSR & SW_2)==0)
        {
            PIOB_CODR|=LCD_BACKLIGHT; // ustawienie 0
            PIOB_SODR|=AUDIO_OUT;
            delay(5);
            PIOB_CODR|=AUDIO_OUT;
            delay(5);
        }
    }

    return 0;
}
