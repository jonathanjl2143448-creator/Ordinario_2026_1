
#include <xc.h>
#include "ioc.h"
#include <stdio.h>


extern unsigned char status;
extern volatile unsigned char modo;

void IOC_Initialize(void)
{
    /* Limpiar las banderas de interrupcion del puerto B */
    IOCBF = 0x00;

    /* Limpiar las banderas de interrupcion del puerto C */
    IOCCF = 0x00;

    /* Habilitar la interrupcion IOC (IOCIE = 1) */
    PIE0 = 0x80;

    /* Habilitar flanco descendente en RB4 (RESET) */
    IOCBN = 0x10;

    /* Habilitar flanco descendente en RC0, RC1, RC2 y RC3 */
    /* RC0: Modo manual */
    /* RC1: Modo fijo 50% */
    /* RC2: Modo intermitente 33% */
    /* RC3: Modo OFF */
    IOCCN = 0x0F;
    
    
}

void __interrupt(__irq(IRQ_IOC)) IOC_ISR(void) 
{
       //Haciendo primero lo que es el reset que esta en la terminal RB4
    if((IOCBF&0x10)== 0x10){        
        IOCBF &= 0xEF;
                RESET();
    /*lo que menciona esta instruccion es  si se presiona lo que es RB4 y es igual que 0001 0000
     o sea que esta en 1 lo que es RB4, entonces este va a entrar al if y una vez que entra
     * bajamos lo que es la bandera, haciendo un enmascaramiento o sea
     *         0001 0000
     *       * 1110 1111 
     * dando 0000 0000
     * 
     * uno vez este le va a dar el reset al micro   
     * 
     */
    }
    
    /*RC0- como el modo manual*/
    if((IOCCF&0x01)== 0x01){    
        IOCCF &= 0xFE;
        modo=1;
        
        /*Aqui sigue siendo la misma idea si se presiona lo que es el RC0 entonces
         la la bandera se va a levantar y la vamos a limpiar con el enmascaramiento
         luego con la variable modo lo que hace es que nosotros vamos a saleccionar el modo en el main
         * en este caso el modo manual va a ser el primero
         */
    }
    
    /*RC1- como el modo 2 que es el 50% del duty cycle*/
    
    if ((IOCCF&0x02)==0x02){        
        IOCCF &= 0XFD;
        modo=2;
    }
    
    /*RC2- como el modo 3 que es el 33% del duty cycle
     el cual es el intermitente
     */
    if ((IOCCF&0x04)==0x04){        
        IOCCF &= 0XFB;
        modo=3;
    }
    
    /*RC3- Modo OFF*/
    if ((IOCCF&0x08)==0x08){        
        IOCCF &= 0XF7;
        modo=4;
    }       
}

