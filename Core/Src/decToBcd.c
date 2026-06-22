#include "stdint.h"

uint8_t DecToBCD(uint8_t val)
{
    return ((val / 10) << 4) | (val % 10);
}
