#include "tiled_stream.h"

void tiledSeek(uint8_t** str, uint8_t* pos)
{
    *str = pos;
}

uint8_t tiledRead8(const uint8_t** str)
{
    uint8_t val = (*str)[0];
    *str += 1;
    return val;
}

uint16_t tiledRead16Be(const uint8_t** str)
{
    uint16_t val = tiledPeek16Be(*str);
    *str += 2;
    return val;
}

uint16_t tiledRead16Le(const uint8_t** str)
{
    uint16_t val = tiledPeek16Le(*str);
    *str += 2;
    return val;
}

uint32_t tiledRead32Be(const uint8_t** str)
{
    uint32_t val = tiledPeek32Be(*str);
    *str += 4;
    return val;
}

uint32_t tiledRead32Le(const uint8_t** str)
{
    uint32_t val = tiledPeek32Le(*str);
    *str += 4;
    return val;
}

void tiledWrite8(uint8_t** str, uint8_t val)
{
    *str[0] = val;
    *str += 1;
}

void tiledWrite16Be(uint8_t** str, uint16_t val)
{
    *((uint16_t**)str)[0] = tiledTo16Be(val);
    *str += 2;
}

void tiledWrite16Le(uint8_t** str, uint16_t val)
{
    *((uint16_t**)str)[0] = tiledTo16Le(val);
    *str += 2;
}

void tiledWrite32Be(uint8_t** str, uint32_t val)
{
    *((uint32_t**)str)[0] = tiledTo32Be(val);
    *str += 4;
}

void tiledWrite32Le(uint8_t** str, uint32_t val)
{
    *((uint32_t**)str)[0] = tiledTo32Le(val);
    *str += 4;
}

void tiledOverlappingCopy(uint8_t** str, int amount, int window)
{
    for (int i = 0; i < amount; i++)
    {
        (*str)[i] = (*str)[i - window];
    }
    *str += amount;
}
