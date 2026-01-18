#include <xc.h>
#include "config.h"
#include "LCD.h"
#include "Matriz.h"
#include "ADC.h"

#define MAX_VAL 999

// ---------------- MODOS PORTB ----------------
static void LCD_Mode(void)
{
    TRISB = 0x00;
}

static void Keypad_Mode(void)
{
    TRISB = 0x0F;
}

// ---------------- PWM INIT ----------------
void PWM_Init(void)
{
    TRISCbits.TRISC2 = 0;     // RC2 = CCP1 (PWM)

    PR2 = 255;                // Periodo PWM
    T2CONbits.T2CKPS = 0b11;  // Prescaler 1:16
    T2CONbits.TMR2ON = 1;     // Timer2 ON

    CCP1CONbits.CCP1M = 0b1100; // CCP1 en modo PWM
    CCPR1L = 0;                 // Duty inicial
}

void main(void)
{
    // -------- PINES DE CONTROL --------
    TRISCbits.TRISC3 = 0; // RS
    TRISCbits.TRISC5 = 0; // E
    TRISCbits.TRISC7 = 0; // Buzzer
    TRISCbits.TRISC0 = 0; // LED
    TRISCbits.TRISC2 = 0; // PWM (CCP1)

    LCD_Mode();
    LCD_Init();
    LCD_Cmd(LCD_CLEAR);

    ADC_Init();
    Keypad_Init();
    PWM_Init();

    // -------- VARIABLES --------
    int valor = 0;
    int referencia = 0;    // LED (AN0)
    int ref_buzzer = 0;    // Buzzer (AN2)

    unsigned int adc_an0 = 0;
    unsigned int adc_an1 = 0;
    unsigned int adc_an2 = 0;

    char k = 0;
    char last_k = 0;

    while(1)
    {
        // -------- ADC --------
        adc_an0 = ADC_Read(0);   // Potenciómetro / Termistor
        adc_an1 = ADC_Read(1);   // VU meter
        adc_an2 = ADC_Read(2);   // LDR

        // -------- LED --------
        if(adc_an0 > referencia) PORTCbits.RC0 = 1;
        else                     PORTCbits.RC0 = 0;

        // -------- BUZZER --------
        if(adc_an2 > ref_buzzer)
            PORTCbits.RC7 = 1;
        else
            PORTCbits.RC7 = 0;

        // -------- PWM (VENTILADOR) --------
        CCPR1L = adc_an1 >> 2;   // 0?1023 ? 0?255

        // -------- LCD --------
        LCD_Mode();

        LCD_Cmd(0x80);
        LCD_Print("VAL:");
        LCD_Write((valor/100)%10 + '0');
        LCD_Write((valor/10)%10 + '0');
        LCD_Write(valor%10 + '0');

        LCD_Print(" A:");
        LCD_Print_4Digits(adc_an0);

        LCD_Clear_Line(2);
        LCD_Cmd(0xC0);

        LCD_Print("REF:");
        LCD_Write((referencia/100)%10 + '0');
        LCD_Write((referencia/10)%10 + '0');
        LCD_Write(referencia%10 + '0');

        LCD_Print(" B:");
        LCD_Print_4Digits(adc_an2);

        // -------- TECLADO --------
        Keypad_Mode();
        k = Get_Key();

        if(k != 0 && last_k == 0)
        {
            if(k >= '0' && k <= '9')
                valor = (valor * 10 + (k - '0')) % 1000;
            else if(k == 'A')
            {
                if(valor < MAX_VAL) valor++;
            }
            else if(k == 'B')
            {
                if(valor > 0) valor--;
            }
            else if(k == 'D')
            {
                referencia = valor;     // LED
            }
            else if(k == 'C')
            {
                ref_buzzer = valor;     // Buzzer
            }
            else if(k == '*')
            {
                valor = 0;
                referencia = 0;
                ref_buzzer = 0;
                LCD_Mode();
                LCD_Cmd(LCD_CLEAR);
            }
        }

        if(k == 0) last_k = 0;
        else       last_k = k;

        LCD_Mode();
        PORTB = 0x00;

        __delay_ms(10);
    }
}
