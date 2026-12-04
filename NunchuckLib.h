/* 
 * File:   NunchuckLib.h
 * Author: liamm
 *
 * Created on November 30, 2026, 7:06 PM
 */

#ifndef NUNCHUCKLIB_H
#define	NUNCHUCKLIB_H

#ifdef	__cplusplus
extern "C" {
#endif

    uint8_t initNunchuck();
    uint8_t readNunchuck();
    
    typedef struct {
        uint8_t raw[6];
        uint8_t joyX;
        uint8_t joyY;
        uint8_t acclX; // 10-bit (0..1023)
        uint8_t acclY; // 10-bit (0..1023)
        uint8_t acclZ; // 10-bit (0..1023)
        uint8_t btnC;       // true when pressed
        uint8_t btnZ;       // true when pressed
    } NunchuckData_t;

    extern NunchuckData_t NunchuckData;

#ifdef	__cplusplus
}
#endif

#endif	/* NUNCHUCKLIB_H */

