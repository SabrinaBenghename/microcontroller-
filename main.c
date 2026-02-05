#include <pic.h> // General header for PIC12 family microcontrollers

#define EV GPIO.GP5     // Electrovalve (output)
#define BP1 GPIO.GP4    // Indicator (input)
#define LED GPIO.GP3    // LED (output)
#define BUZZER GPIO.GP2 // Buzzer (output)
#define SW1 GPIO.GP1    // Door detector (input)
#define SW2 GPIO.GP0    // Water level detector (input)

unsigned short int indice = 0, mode = 0, i = 0;

// Simple delay function in milliseconds
void Delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
    {
        for (j = 0; j < 1000; j++)
        {
            // Small loop to create a delay
        }
    }
}

void main()
{
    TRISIO = 0b0010011; // Set input (1) and output (0) pins
    ANSEL = 0;          // Disable analog inputs (set to digital mode)
    CMCON = 0x07;       // Disable comparators
    GPIO = 0;           // Initialize GPIO to 0 (clear all pins)

    while (1)
    {
        if (PORTB.F7 == 0)
        {                 // If BP1 button is pressed
            PORTB.F1 = 1; // Set BP1 indicator ON
            PORTB.F0 = 0; // Set BP0 OFF
            PORTB.F3 = 0; // Set LED OFF
        }
        else
        {
            if (PORTB.F6 == 1)
            { // If SW1 is pressed
                if (indice == 0)
                {
                    indice = 1;
                    mode = 1;
                }
            }
            else
            {
                indice = 0;
            }

            if (mode == 0)
            {
                PORTB.F3 = 0; // LED OFF
                PORTB.F1 = 0; // BP1 OFF
                PORTB.F0 = 0; // BP0 OFF
            }
            else
            {
                PORTB.F3 = 1; // LED ON
                for (i = 0; i < 25; i++)
                {
                    PORTB.F0 = ~PORTB.F0; // Toggle BP0
                    Delay_ms(250);
                }
                PORTB.F3 = 0; // LED OFF
                PORTB.F1 = 0; // BP1 OFF
                for (i = 0; i < 6; i++)
                {
                    PORTB.F1 = ~PORTB.F1; // Toggle BP1
                    Delay_ms(500);
                }
                mode = 0;
            }
        }

        if (SW1 == 1)
        { // If door detector (SW1) is pressed
            if (BP1 == 1)
            { // If BP1 is pressed
                if (indice == 0)
                {
                    indice = 1;
                    mode = 1;
                }
            }
            else
            {
                indice = 0;
            }

            if (mode == 0)
            {
                EV = 0;     // Electrovalve OFF
                BUZZER = 0; // Buzzer OFF
                LED = 0;    // LED OFF
            }
            else
            {
                EV = 1; // Electrovalve ON
                for (i = 0; i < 60; i++)
                {
                    LED = ~LED; // Toggle LED
                    Delay_ms(500);
                }
                EV = 0;     // Electrovalve OFF
                BUZZER = 0; // Buzzer OFF
                for (i = 0; i < 6; i++)
                {
                    BUZZER = ~BUZZER; // Toggle Buzzer
                    Delay_ms(500);
                }
                mode = 0;
            }
        }
        else
        {
            BUZZER = 1; // Set Buzzer ON when door is not detected
            LED = 0;    // LED OFF
            EV = 0;     // Electrovalve OFF
        }
    }
}
