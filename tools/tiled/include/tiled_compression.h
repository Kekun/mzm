#ifndef TILED_COMPRESSION_H
#define TILED_COMPRESSION_H

#include <stdint.h>

int tiledDecompRLE(const uint8_t* src, uint8_t* dst);
// int tiledCompRLE(const uint8_t* src, int length, uint8_t* dst);
int tiledDecompLZ77(const uint8_t* src, uint8_t* dst);
int tiledCompLZ77(const uint8_t* src, int length, uint8_t* dst);

#endif /* TILED_COMPRESSION_H */
