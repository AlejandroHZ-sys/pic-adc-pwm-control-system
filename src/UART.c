//#include <xc.h>
//#include "UART.h"
//
//volatile char UART_rxBuffer[33];
//volatile unsigned char UART_rxReady = 0;
//volatile unsigned char rx_index = 0;
//
//void UART_Init(void){
//    TXSTAbits.BRGH = 1;      // Alta velocidad
//    SPBRG = 25;              // 9600 bps @ 4MHz
//    SYNC = 0;                // Modo asíncrono
//    SPEN = 1;                // Habilita puerto serial
//    TXEN = 1;                // Transmisión habilitada
//    CREN = 1;                // Recepción continua
//    TRISCbits.TRISC6 = 1;    // TX (RC6)
//    TRISCbits.TRISC7 = 1;    // RX (RC7)
//}
//
//void UART_EnableInterrupt(void){
//    RCIE = 1;   // Interrupción por recepción habilitada
//    PEIE = 1;   // Interrupciones periféricas
//    GIE  = 1;   // Interrupciones globales
//}
//
//void UART_TxChar(char c){
//    while(!TXIF);            // Espera buffer TX listo
//    TXREG = c;
//}
//
//void UART_TxString(const char *str){
//    while(*str != '\0'){
//        UART_TxChar(*str++);
//    }
//    UART_TxChar('\r');        // Fin de mensaje
//}
//
//// --- Interrupción UART ---
//void __interrupt() UART_ISR(void){
//    if(RCIF){ // Dato recibido
//        char rx = RCREG;
//
//        // Error de sobreflujo: limpiar
//        if(OERR){
//            CREN = 0;
//            CREN = 1;
//        }
//
//        // Guardar dato recibido
//        if(rx == '\r'){ // Fin de mensaje
//            UART_rxBuffer[rx_index] = '\0';
//            UART_rxReady = 1;
//            rx_index = 0;
//        } else {
//            if(rx_index < 32){
//                UART_rxBuffer[rx_index++] = rx;
//            }
//        }
//        RCIF = 0;
//    }
//}
