/*
 * LCD.c
 * PIC16F873A + LCD 16x2 modo 8-bit
 */

#include <xc.h>
#include "config.h"
#include "LCD.h"

static void lcd_pulse_E(void)
{
    // Pulso de habilitación
    E_bit = 1;
    __delay_us(LCD_EN_PULSE_US);
    E_bit = 0;
    __delay_us(LCD_EN_PULSE_US);
}

void LCD_Cmd(unsigned char cmd)
{
    RS_bit = 0;          // Comando
    PORTB  = cmd;        // Poner dato en bus
    lcd_pulse_E();

    // Si es CLEAR (0x01) o HOME (0x02): espera larga
    if(cmd == 0x01 || cmd == 0x02) {
        __delay_ms(LCD_SLOW_CMD_MS);
    }
}

void LCD_Init(void)
{
    
    TRISB = 0x00; // D0..D7 como salida

    // Direcciones de pines usados por LCD
    TRISCbits.TRISC3 = 0;   // RS como salida
    TRISCbits.TRISC5 = 0;   // E  como salida
    

    // Estados iniciales
    RS_bit = 0;
    E_bit  = 0;
    PORTB  = 0x00;

    __delay_ms(30);         // espera power-on del LCD

    // Secuencia mínima de arranque en 8-bit
    LCD_Cmd(LCD_8B);
    __delay_ms(5);

    LCD_Cmd(LCD_DON_COFF);
    __delay_ms(5);

    LCD_Cmd(LCD_CLEAR);     // clear (lento)
    // __delay_ms dentro de LCD_Cmd ya cubre el tiempo largo
}

void LCD_Write(char data)
{
    RS_bit = 1;    // Datos
    PORTB  = (unsigned char)data;
    lcd_pulse_E();
}

void LCD_Bs(void)
{
    // Mueve cursor a la izquierda, escribe espacio, vuelve a la izquierda
    LCD_Cmd(0x10);     // Cursor left (rápido)
    LCD_Write(' ');
    LCD_Cmd(0x10);
}

void LCD_Print(const char *s)
{
    while(*s){
        LCD_Write(*s++);
    }
}


void LCD_Print_4Digits(unsigned int value)
{
    char d[4];

    d[0] = (value / 1000) % 10 + '0';
    d[1] = (value / 100)  % 10 + '0';
    d[2] = (value / 10)   % 10 + '0';
    d[3] = (value % 10)         + '0';

    LCD_Write(d[0]);
    LCD_Write(d[1]);
    LCD_Write(d[2]);
    LCD_Write(d[3]);
}


void LCD_Clear_Line(unsigned char line)
{
    if(line == 1)
        LCD_Cmd(0x80);   // Línea 1
    else
        LCD_Cmd(0xC0);   // Línea 2

    for(unsigned char i = 0; i < 16; i++)
        LCD_Write(' ');
}