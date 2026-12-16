#include <xc.h>
#include "main.h"
#include "clock.h"
#include "gpio.h"
#include "timer0.h"
#include "lcd.h"
#include "ioc.h"
#include "adc.h"
#include "pwm1.h"
#include <stdio.h>

unsigned char status;

volatile unsigned char modo = 1;

unsigned short ADC_actual;
unsigned short ADC_anterior = 0xFFFF;

void main(void)
{
    char Vadc_string[20];
    float Vadc = 0;
    float Duty = 0;

    /* System Clock Initialization */
    CLOCK_Initialize();

    /* Config Timer0 */
    TIMER0_Initialize();

    TIMER0_Delay_ms(100);

    /* Config PortA */
    PortA_Initialize();

    /* Config PortB */
    PortB_Initialize();

    /* Config PortC */
    PortC_Initialize();

    /* Config PortD */
    PortD_Initialize();

    /* Config PortE */
    PortE_Initialize();

    /* Config PortF */
    PortF_Initialize();

    /* Config ADC */
    ADC_Initialize();

    /* Config PWM1 */
    PWM1_Initialize();

    /* Config LCD */
    LCD_Initialize();

    LCD_CLEAR_DISPLAY();

    /* Config IOC */
    IOC_Initialize();

    /* Enable interrupts */
    ei();

    /* infinite loop */
    while(1)
    {
        // Iniciar conversion del ADC
        ADC_Start();

        // Esperar a que termine la conversion
        while((ADCON0 & 0x01) != 0x00);

        ADC_actual = ADRES;

        // Calcular voltaje analogico
        Vadc = ADC_actual * (float)1.22E-03;

        /* LEDS DE RANGO */

        if(Vadc <= 1.75)
        {
            LATD = 0x01;
        }
        else if(Vadc <= 3.5)
        {
            LATD = 0x02;
        }
        else
        {
            LATD = 0x04;
        }

        /* MODO MANUAL */

        if(modo == 1)
        {
            // Asignar resultado del ADC al PWM
            PWM1S1P1H = ADRESH;
            PWM1S1P1L = ADRESL;

            // Recargar LD
            PWM1CON |= 0x04;

            if(ADC_actual != ADC_anterior)
            {
                // Calcular ciclo de trabajo
                Duty = (ADC_actual / 4096.0) * 100;

                // Convertir a string
                sprintf(Vadc_string,
                        "Va=%.2fVpwm=%3.0f%%\n",
                        Vadc, Duty);

                LCD_LOCATE(1,1);
                LCD_printstring("Modo manual     \n");

                LCD_LOCATE(2,1);
                LCD_printstring(Vadc_string);

                ADC_anterior = ADC_actual;
            }
        }

        /* MODO FIJO 1 */

        else if(modo == 2)
        {
            // PWM al 25%
            PWM1S1P1H = 0x04;
            PWM1S1P1L = 0x00;

            // Recargar LD
            PWM1CON |= 0x04;

            LCD_LOCATE(1,1);
            LCD_printstring("Modo fijo 1     \n");

            LCD_LOCATE(2,1);
            LCD_printstring("PWM: 25%        \n");

            ADC_anterior = 0xFFFF;
        }

        /* MODO FIJO 2 */

        else if(modo == 3)
        {
            // PWM al 75%
            PWM1S1P1H = 0x0C;
            PWM1S1P1L = 0x00;

            // Recargar LD
            PWM1CON |= 0x04;

            LCD_LOCATE(1,1);
            LCD_printstring("Modo fijo 2     \n");

            LCD_LOCATE(2,1);
            LCD_printstring("PWM: 75%        \n");

            ADC_anterior = 0xFFFF;
        }

        /* MODO OFF */

        else if(modo == 4)
        {
            // PWM al 0%
            PWM1S1P1H = 0x00;
            PWM1S1P1L = 0x00;

            // Recargar LD
            PWM1CON |= 0x04;

            LCD_LOCATE(1,1);
            LCD_printstring("Modo OFF        \n");

            LCD_LOCATE(2,1);
            LCD_printstring("PWM: 0%         \n");

            ADC_anterior = 0xFFFF;
        }

    } /* while */

    return;

} /* main */