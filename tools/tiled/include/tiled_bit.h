#ifndef TILED_BIT_H
#define TILED_BIT_H

#include <stdbit.h>
#include <stdint.h>

#define TILED_SWAP16(val) ((uint16_t) ( \
    (uint16_t) ((uint16_t) (val) >> 8) | \
    (uint16_t) ((uint16_t) (val) << 8)))

#define TILED_SWAP32(val) ((uint32_t) ( \
    (((uint32_t) (val) & (uint32_t) 0x000000ffU) << 24) | \
    (((uint32_t) (val) & (uint32_t) 0x0000ff00U) << 8) | \
    (((uint32_t) (val) & (uint32_t) 0x00ff0000U) >> 8) | \
    (((uint32_t) (val) & (uint32_t) 0xff000000U) >> 24)))

static inline uint16_t tiledFrom16Be(uint16_t val)
{
    return __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_BIG__ ? val : TILED_SWAP16 (val);
}

static inline uint16_t tiledFrom16Le(uint16_t val)
{
    return __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_LITTLE__ ? val : TILED_SWAP16 (val);
}

static inline uint32_t tiledFrom32Be(uint32_t val)
{
    return __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_BIG__ ? val : TILED_SWAP32 (val);
}

static inline uint32_t tiledFrom32Le(uint32_t val)
{
    return __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_LITTLE__ ? val : TILED_SWAP32 (val);
}

#define tiledTo16Be tiledFrom16Be
#define tiledTo16Le tiledFrom16Le
#define tiledTo32Be tiledFrom32Be
#define tiledTo32Le tiledFrom32Le

#endif /* TILED_BIT_H */
