#include "display.h"

extern SPI_HandleTypeDef hspi1;

extern uint8_t rtc_sec;
extern uint8_t rtc_min;
extern uint8_t rtc_hr;

void TB62706_Send48Bits(uint8_t *tx_data)
{
    HAL_GPIO_WritePin(LE_PIN_GPIO_Port, LE_PIN_Pin, GPIO_PIN_RESET);

    HAL_SPI_Transmit(&hspi1, tx_data, 6, HAL_MAX_DELAY);

    HAL_Delay(1);

    HAL_GPIO_WritePin(LE_PIN_GPIO_Port, LE_PIN_Pin, GPIO_PIN_SET);

    HAL_Delay(1);

    HAL_GPIO_WritePin(LE_PIN_GPIO_Port, LE_PIN_Pin, GPIO_PIN_RESET);
}


const uint8_t seg_ca[10] =
{
    0xC0,   // 0
    0xF9,   // 1
    0xA4,   // 2
    0xB0,   // 3
    0x99,   // 4
    0x92,   // 5
    0x82,   // 6
    0xF8,   // 7
    0x80,   // 8
    0x90    // 9
};


void Display_Time(uint8_t hh, uint8_t mm, uint8_t ss)
{
    uint8_t tx_data[6];

    tx_data[5] = Remap_SS(EncodeDigit(ss % 10));
    tx_data[4] = Remap_SS(EncodeDigit(ss / 10));

    tx_data[3] = Remap_MM(EncodeDigit(mm % 10));
    tx_data[2] = Remap_MM(EncodeDigit(mm / 10));

    tx_data[1] = Remap_HH(EncodeDigit(hh % 10));
    tx_data[0] = Remap_HH(EncodeDigit(hh / 10));

    TB62706_Send48Bits(tx_data);
}




void Display_Test(void)
{
    uint8_t tx_data[6];

    uint8_t digit = Remap_SS(EncodeDigit(0));


    tx_data[0] = digit;
    tx_data[1] = digit;
    tx_data[2] = digit;
    tx_data[3] = digit;
    tx_data[4] = digit;
    tx_data[5] = digit;

    TB62706_Send48Bits(tx_data);
}




uint8_t EncodeDigit(uint8_t digit)
{
    switch(digit)
    {
        case 0: return 0xC0;
        case 1: return 0xF9;
        case 2: return 0xA4;
        case 3: return 0xB0;
        case 4: return 0x99;
        case 5: return 0x92;
        case 6: return 0x82;
        case 7: return 0xF8;
        case 8: return 0x80;
        case 9: return 0x90;
        default: return 0xFF;
    }
}


uint8_t Remap_SS(uint8_t seg)
{
    uint8_t out = 0;

    if(!(seg & (1<<1))) out |= (1<<0);   // B -> OUT0
    if(!(seg & (1<<0))) out |= (1<<1);   // A -> OUT1
    if(!(seg & (1<<5))) out |= (1<<2);   // F -> OUT2
    if(!(seg & (1<<6))) out |= (1<<3);   // G -> OUT3

    // OUT4 = Indicator LED (D9/D10)

    if(!(seg & (1<<3))) out |= (1<<7);   // D -> OUT5
    if(!(seg & (1<<2))) out |= (1<<6);   // C -> OUT6
    if(!(seg & (1<<4))) out |= (1<<5);   // E -> OUT7

    return out;
}


uint8_t Remap_MM(uint8_t seg)
{
    uint8_t out = 0;

    if(!(seg & (1<<1))) out |= (1<<0);   // B
    if(!(seg & (1<<0))) out |= (1<<1);   // A
    if(!(seg & (1<<5))) out |= (1<<2);   // F
    if(!(seg & (1<<6))) out |= (1<<3);   // G

    if(!(seg & (1<<7))) out |= (1<<4);   // DP -> OUT4

    if(!(seg & (1<<3))) out |= (1<<7);   // D
    if(!(seg & (1<<2))) out |= (1<<6);   // C
    if(!(seg & (1<<4))) out |= (1<<5);   // E

    return out;
}

uint8_t Remap_HH(uint8_t seg)
{
    uint8_t out = 0;

    if(!(seg & (1<<1))) out |= (1<<0);   // B
    if(!(seg & (1<<0))) out |= (1<<1);   // A
    if(!(seg & (1<<5))) out |= (1<<2);   // F
    if(!(seg & (1<<6))) out |= (1<<3);   // G

    // OUT4 = Indicator LED (D7/D8)

    if(!(seg & (1<<3))) out |= (1<<7);   // D
    if(!(seg & (1<<2))) out |= (1<<6);   // C
    if(!(seg & (1<<4))) out |= (1<<5);   // E

    return out;
}


/*

 uint8_t RemapSegments(uint8_t seg)
{
    uint8_t out = 0;

    if(!(seg & (1 << 1)))
    	out |= (1 << 0);   // B -> OUT0

    if(!(seg & (1 << 0)))
    	out |= (1 << 1);   // A -> OUT1

    if(!(seg & (1 << 5)))
    	out |= (1 << 2);   // F -> OUT2

    if(!(seg & (1 << 6)))
    	out |= (1 << 3);   // G -> OUT3

    if(!(seg & (1 << 4)))
    	out |= (1 << 4);   // E -> OUT4

    if(!(seg & (1 << 3)))
    	out |= (1 << 5);   // D -> OUT5

    if(!(seg & (1 << 2)))
    	out |= (1 << 6);   // C -> OUT6

    if(!(seg & (1 << 7)))
    	out |= (1 << 7);   // DP -> OUT7


    return out;
}
*/
