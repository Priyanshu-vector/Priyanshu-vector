#ifndef DISPLAY_H
#define DISPLAY_H

#include "main.h"

void TB62706_Send48Bits(uint8_t *tx_data);

#endif

void Display_Test(void);

uint8_t EncodeDigit(uint8_t digit);

uint8_t Remap_SS(uint8_t seg);

uint8_t Remap_MM(uint8_t seg);

uint8_t Remap_HH(uint8_t seg);

//uint8_t RemapSegments(uint8_t seg);
