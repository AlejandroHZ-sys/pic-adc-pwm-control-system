/*
 * File:   main.c
 * Author: 
 * Alejandro Hernández Zamora
 * Oswaldo Gil Valentín
 * Alejandro Ángel Pérez
 * Olguin Hernandez Johan Gael
 * Díaz Peña Alfredo Yael
 * Created on 12 de octubre de 2025
 */

#define C1 PORTBbits.RB0
#define C2 PORTBbits.RB1
#define C3 PORTBbits.RB2
#define C4 PORTBbits.RB3
#define FA 0xE0
#define FB 0xD0
#define FC 0xB0
#define FD 0x70



void Keypad_Init(void);
char Get_Key(void);
