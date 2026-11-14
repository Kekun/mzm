#ifndef TILED_STREAM_H
#define TILED_STREAM_H

#include "tiled_bit.h"

static inline uint8_t tiledPeek8(const uint8_t* str)
{
    return str[0];
}

static inline uint16_t tiledPeek16Be(const uint8_t* str)
{
    return tiledFrom16Be(((const uint16_t*)str)[0]);
}

static inline uint16_t tiledPeek16Le(const uint8_t* str)
{
    return tiledFrom16Le(((const uint16_t*)str)[0]);
}

static inline uint32_t tiledPeek32Be(const uint8_t* str)
{
    return tiledFrom32Be(((const uint32_t*)str)[0]);
}

static inline uint32_t tiledPeek32Le(const uint8_t* str)
{
    return tiledFrom32Le(((const uint32_t*)str)[0]);
}

void tiledSeek(uint8_t** str, uint8_t* pos);
uint8_t tiledRead8(const uint8_t** str);
uint16_t tiledRead16Be(const uint8_t** str);
uint16_t tiledRead16Le(const uint8_t** str);
uint32_t tiledRead32Be(const uint8_t** str);
uint32_t tiledRead32Le(const uint8_t** str);
void tiledWrite8(uint8_t** str, uint8_t val);
void tiledWrite16Be(uint8_t** str, uint16_t val);
void tiledWrite16Le(uint8_t** str, uint16_t val);
void tiledWrite32Be(uint8_t** str, uint32_t val);
void tiledWrite32Le(uint8_t** str, uint32_t val);
void tiledOverlappingCopy(uint8_t** str, int amount, int window);

#endif /* TILED_STREAM_H */
