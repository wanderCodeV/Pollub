# Zadanie 8.1

Napisz obsługę joysticka. Korzystając z przykładu prezentowanego w instrukcji dopisz konfigurację portu A oraz rozwiń pętlę główną programu analogicznie do przycisków SW1 i
SW2. Poprzez testowanie bitu w rejestrze PDSR wykryj jeden z pięciu stan zwracany przez joystick. Wykryty stan joysticka wyświetl na wyświetlaczu LCD, którego makietę
przedstawiono na rys. 8.1.
Użyj następujących definicji:
```c
// zdefiniowanie portu odpowiadajacego za joystick skierowany w gore JOY_UP
#define JOY_UP PIOA_SODR_P9         
// zdefiniowanie portu odpowiadajacego za joystick wcisniety JOY_ENTER
#define JOY_ENTER PIOA_SODR_P15
// zdefiniowanie portu odpowiadajacego za joystick skierowany w lewo JOY_LEFT     
#define JOY_LEFT PIOA_SODR_P7
// zdefiniowanie portu odpowiadajacego za joystick skierowany w dol JOY_DOWN        
#define JOY_DOWN PIOA_SODR_P8
// zdefiniowanie portu odpowiadającego za joystick skierowany w prawo JOY_RIGHT
#define JOY_RIGHT PIOA_SODR_P14      
```
Wyświetl pozycje przycisków i joysticka na wyświetlaczu LCD w postaci tekstowej. W tym celu użyj funkcji:
```c
InitLCD();                                    //inicjalizacja LCD
LCDSettings();                                //ustawienie LCD
LCDClearScreen();                             // wyczyszczenie ekranu
//LCDWrite130x130bmp();                       //wyświetlenie BMP (zdef w pliku bmp.h)
PIOB_SODR|=LCD_BACKLIGHT;                     // ustawienie podświetlenia na 1
LCDPutStr("TEST",20,20,LARGE,WHITE,BLACK);    // wyświetlenie tekstu na wyświetlaczu
```
