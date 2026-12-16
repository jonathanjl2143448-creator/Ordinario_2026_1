#include <xc.h>
#include "pwm1.h"


/* PWM Initialization */
void PWM1_Initialize(void) {  
     
    /* PWM1S1P1_OUT is connected to RF3 pin */
    RF3PPS = 0x18; /*Esta parte es 0x18, porque es lo que esta dicho en la datasheet en la salida de
                    PWM1S1P1_OUT y se pone RF3 o sea el pin y el puerto, en esta salida solo se puede poner
                    * en el puerto F y C
                    */
    
    /* PWM1 Compare clock source = HFINTOSC */
    PWM1CLK = 0x03;  // este es para activar lo que es el HFINTOSC
    
    /* PWM Clock Prescale Value = 63 */
    PWM1CPRE = 0x05; // en el prescaler voy a usar 5 y como se le suma un 1 es 6 
    
    PWM1PRH = 0x0F;
    PWM1PRL = 0xFF;// estos dos lo que determina es el tiempo completo
    
    /* PWM11 output is high true; PWM12 output is high-true. left-aligned mode */
    PWM1S1CFG = 00;
        
    PWM1S1P1H = 0x00; // determina lo que es el tiempo en alto de tON
    PWM1S1P1L = 0x00; // determina lo que es el tiempo en bajo de tON
    
    // en esta parte aqui se va a determinar lo que es el led apagado (PWMS1P1H)
   
    
     /* PWMC is enabled; reload registers */
    PWM1CON = 0x84;
    
    // descomponiendo esto en 1000 0100 , el bit 7 lo que hace es habilitar el pwm  (EN)
    // ahora el bit 2, lo que hace es que solicita la carga de los nuevos valores del periodo y duty cycle (LD)
}
