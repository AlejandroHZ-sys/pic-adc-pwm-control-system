#include <xc.h>
#include "config.h"
#include "Matriz.h"

void Keypad_Init(void){
    //TRISB = 0x0F;              // RB0?RB3 entradas, RB4?RB7 salidas
    OPTION_REGbits.nRBPU = 0;  // Pull-ups internos habilitados
}

char Get_Key(void)
{
    // Fila 1
    PORTB = FA;
    __delay_us(50);
    if(!C1) return '1';
    if(!C2) return '2';
    if(!C3) return '3';
    if(!C4) return 'A';

    // Fila 2
    PORTB = FB;
    __delay_us(50);
    if(!C1) return '4';
    if(!C2) return '5';
    if(!C3) return '6';
    if(!C4) return 'B';

    // Fila 3
    PORTB = FC;
    __delay_us(50);
    if(!C1) return '7';
    if(!C2) return '8';
    if(!C3) return '9';
    if(!C4) return 'C';

    // Fila 4
    PORTB = FD;
    __delay_us(50);
    if(!C1) return '*';
    if(!C2) return '0';
    if(!C3) return '#';
    if(!C4) return 'D';

    return 0;  // no hay tecla
}
