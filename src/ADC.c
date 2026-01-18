#include "ADC.h"

void ADC_Init(void)
{
    // Formato a la izquierda, AN0-AN2 analógicos
    ADCON1bits.ADFM = 1;     // Justificado a la izquierda
    ADCON1bits.PCFG = 0b100; // AN0, AN1, AN2 analógicos

    // Reloj interno RC
    ADCON0bits.ADCS = 0b11;

    // Canal inicial AN0
    ADCON0bits.CHS = 0;

    // Encender ADC
    ADCON0bits.ADON = 1;

    // Pines como entrada
    TRISAbits.TRISA0 = 1;
    TRISAbits.TRISA1 = 1;
    TRISAbits.TRISA2 = 1;
}

unsigned int ADC_Read(unsigned char channel)
{
    ADCON0bits.CHS = channel;   // Selecciona canal
    __delay_us(20);             // Tiempo de adquisición

    ADCON0bits.GO_DONE = 1;     // Inicia conversión
    while(ADCON0bits.GO_DONE); // Espera fin

    PIR1bits.ADIF = 0;          // Limpia bandera

    return ((unsigned int)ADRESH << 8) | ADRESL;
}
