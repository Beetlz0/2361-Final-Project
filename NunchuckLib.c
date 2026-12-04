#include <p24Fxxxx.h>
#include <stdlib.h>
#include "xc.h"
#include "NunchuckLib.h"
    
#define FCY 16000000UL
#define DefaultAddress 0x52
#define WriteAddress 0xA4
#define ReadAddress 0xA5

#include <libpic30.h>

NunchuckData_t NunchuckData;

void initI2C(){
    I2C1CONbits.I2CEN = 0;
    I2C1BRG = (FCY / 100000) - (FCY / 10000000UL) - 1;
    _MI2C1IF = 0;
    I2C1CONbits.I2CEN = 1;
}

void startTransmit(){
    _MI2C1IF = 0;
    I2C1CONbits.SEN = 1;
    while(I2C1CONbits.SEN){};
    while(!_MI2C1IF); 
    _MI2C1IF = 0;
}

void repeatedStartTransmit(void) {
    _MI2C1IF = 0;
    I2C1CONbits.RSEN = 1;
    while (I2C1CONbits.RSEN) {}
    while (!_MI2C1IF) {}
    _MI2C1IF = 0;
}

void endTransmit(){
    _MI2C1IF = 0;
    I2C1CONbits.PEN = 1;
    while (I2C1CONbits.PEN) {}
    while (!_MI2C1IF) {}
    _MI2C1IF = 0;
}

uint8_t sendByte(uint8_t data){
    _MI2C1IF = 0;
    I2C1TRN = data;
    while (I2C1STATbits.TRSTAT);
    
    while(!_MI2C1IF); 
    _MI2C1IF = 0;
    
    return I2C1STATbits.ACKSTAT;
}


uint8_t writeRegister(uint8_t reg, uint8_t value){
    startTransmit();
    
    if (sendByte(WriteAddress)) {
        endTransmit();
        return 1; // Address NACK
    }
    if (sendByte(reg)) {
        endTransmit();
        return 2; // Register NACK
    }
    if (sendByte(value)) {
        endTransmit();
        return 3; // Data NACK
    }

    endTransmit();
    return 0;
}

uint8_t readByte(uint8_t ack) {
    _MI2C1IF = 0;
    I2C1CONbits.RCEN = 1;
    while (I2C1CONbits.RCEN) {}
    while (!_MI2C1IF) {}
    _MI2C1IF = 0;

    uint8_t byte = I2C1RCV;

    _MI2C1IF = 0;
    I2C1CONbits.ACKDT = ack;
    I2C1CONbits.ACKEN = 1;
    while (I2C1CONbits.ACKEN) {}
    while (!_MI2C1IF) {}
    _MI2C1IF = 0;

    return byte;
}

void decodeNunchuck(){
    NunchuckData.joyX = NunchuckData.raw[0];
    NunchuckData.joyY = NunchuckData.raw[1];
    NunchuckData.acclX = NunchuckData.raw[2];
    NunchuckData.acclY = NunchuckData.raw[3];
    NunchuckData.acclZ = NunchuckData.raw[4];
    NunchuckData.btnZ = (NunchuckData.raw[5] & 0x01) == 0;
    NunchuckData.btnC = (NunchuckData.raw[5] & 0x02) == 0;
}

uint8_t readNunchuck(){
    startTransmit();
    if (sendByte(WriteAddress)) {
        endTransmit();
        return 1; // Write address NACK
    }
    if (sendByte(0x00)) {
        endTransmit();
        return 2; // Register pointer NACK
    }
    endTransmit();
    
    repeatedStartTransmit();
    if (sendByte(ReadAddress)) {
        endTransmit();
        return 3; // Read address NACK
    }

    uint8_t buf[6];
    for (uint8_t i = 0; i < 6; i++) {
        uint8_t send_ack = !(i < 5); // ACK bytes 0..4, NACK final byte 5
        NunchuckData.raw[i] = readByte(send_ack);
    }

    endTransmit();
    decodeNunchuck();
    // Allow Nunchuck ADC conversion time before reading
    return 0;
}

uint8_t initNunchuck(){
    initI2C();
    
    __delay_ms(10);
    
    // Disable encryption (0xF0 = 0x55, then 0xFB = 0x00)
    if (writeRegister(0xF0, 0x55) != 0) {
        return 1;
    }

    __delay_ms(10);
    
    if (writeRegister(0xFB, 0x00) != 0) {
        return 2;
    }
    
    __delay_ms(10);

    return 0;
}


