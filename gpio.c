
#include <xc.h>
#include "gpio.h"

/* PortA initialization */
void PortA_Initialize(void) // aqui es donde va estar lo que es el pin analogico
{
    /* Clear register */
    LATA = 0x00;
    
    ANSELA = 0x02;
    
    WPUA = 0x00;
        
    TRISA = 0x02;
}

/* PortB initialization */
void PortB_Initialize(void)
{
    /* Clear register */
    LATB = 0x00;
    
    ANSELB = 0x00 ;
    
    WPUB = 0x10;
        
    TRISB = 0x10;
}

/* PortC initialization */
void PortC_Initialize(void)
{
    /* Clear register */
    LATC = 0x00;
    
    ANSELC = 0x00;
    
    WPUC = 0x0F;
        
    TRISC = 0x0F;
}
    
/* PortD initialization */
void PortD_Initialize(void)
{
    /* Clear register */
    LATD = 0x00;
    
    ANSELD = 0x00;
    
    WPUD = 0x00;
        
    TRISD = 0x00;
}

/* PortE initialization */
void PortE_Initialize(void)
{
    /* Clear register */
    LATE = 0x00;
    
    ANSELE = 0x00;
    
    WPUE = 0x00;
        
    TRISE = 0x00;
}    

/* PortF initialization */
void PortF_Initialize(void)
{
    /* Clear register */
    LATF = 0x08;
    
    ANSELF = 0x00;
    
    WPUF = 0x00;
        
    TRISF = 0x00;
}
