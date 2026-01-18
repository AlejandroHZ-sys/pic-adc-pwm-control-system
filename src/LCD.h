/*
 * LCD.h
 * PIC16F873A + LCD 16x2 modo 8-bit
 * RS -> RC3, E -> RC5, RW -> GND
 */

#ifndef LCD_H
#define LCD_H

#include <xc.h>
#include "config.h"

// === Pines de control ===
// Asegúrate en el hardware: RS al pin RC3, E al pin RC5, RW a GND
#define RS_bit  PORTCbits.RC3
#define E_bit   PORTCbits.RC5

// Datos D0..D7 del LCD conectados a PORTB

// === Comandos usados ===
#define LCD_8B         0x38   // 8-bit, 2 líneas, 5x8
#define LCD_DON_COFF   0x0E   // Display ON, cursor ON (ajústalo a gusto)
#define LCD_CLEAR      0x01   // Clear display

// Tiempos
#define LCD_EN_PULSE_US     100   // pulso E y cmds rápidos
#define LCD_SLOW_CMD_MS     2     // 0x01, 0x02 necesitan >1.5 ms

void LCD_Init(void);
void LCD_Cmd(unsigned char cmd);
void LCD_Write(char data);
void LCD_Bs(void);
void LCD_Print(const char *s);
void LCD_Print_4Digits(unsigned int value);
void LCD_Clear_Line(unsigned char line);

#endif
