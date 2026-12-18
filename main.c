#include <p24Fxxxx.h>
#define FCY 16000000UL 
#include <libpic30.h>
#include "xc.h"
#include "NunchuckLib.h"

#include <stdio.h>
#include <unistd.h>
//#include <stdio.h>
//#include <stdlib.h>


// CW1: FLASH CONFIGURATION WORD 1 (see PIC24 Family Reference Manual 24.1)
#pragma config ICS = PGx1          // Comm Channel Select (Emulator EMUC1/EMUD1 pins are shared with PGC1/PGD1)
#pragma config FWDTEN = OFF        // Watchdog Timer Enable (Watchdog Timer is disabled)
#pragma config GWRP = OFF          // General Code Segment Write Protect (Writes to program memory are allowed)
#pragma config GCP = OFF           // General Code Segment Code Protect (Code protection is disabled)
#pragma config JTAGEN = OFF        // JTAG Port Enable (JTAG port is disabled)


// CW2: FLASH CONFIGURATION WORD 2 (see PIC24 Family Reference Manual 24.1)
#pragma config I2C1SEL = PRI       // I2C1 Pin Location Select (Use default SCL1/SDA1 pins)
#pragma config IOL1WAY = OFF       // IOLOCK Protection (IOLOCK may be changed via unlocking seq)
#pragma config OSCIOFNC = ON       // Primary Oscillator I/O Function (CLKO/RC15 functions as I/O pin)
#pragma config FCKSM = CSECME      // Clock Switching and Monitor (Clock switching is enabled, 
                                       // Fail-Safe Clock Monitor is enabled)
#pragma config FNOSC = FRCPLL      // Oscillator Select (Fast RC Oscillator with PLL module (FRCPLL))

void setup(void){
    CLKDIVbits.RCDIV = 0;    
    
    AD1PCFG = 0x9fff; // all digital pins
    TRISA = 0b1111111111111110; //most are inputs
    TRISB = 0b1111110010011111;
    
    TRISBbits.TRISB6 = 0; //motor 1 direction output
    TRISBbits.TRISB7 = 0; //motor 2 direction output
}

int main(void){
    setup();
   
    __delay_ms(10);
    initDrive();
    __delay_ms(10);
    
    while(1) {
        updateDrive();
        __delay_ms(1);
        //LATBbits.LATB6 = (NunchuckData.raw[0] >= 0xFA);
        LATBbits.LATB5 = NunchuckData.btnC != 1;
    };
    return 0;
}
