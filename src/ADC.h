#ifndef ADC_H
#define ADC_H

#include <xc.h>
#include "config.h"

void ADC_Init(void);
unsigned int ADC_Read(unsigned char channel);

#endif
