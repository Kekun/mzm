#ifndef TILED_GRAPHICS_H
#define TILED_GRAPHICS_H

#include <stdint.h>

#define TILED_RED(c) (c & 0x1f)
#define TILED_GREEN(c) ((c >> 5) & 0x1f)
#define TILED_BLUE(c) ((c >> 10) & 0x1f)

#define TILED_PALETTE_LEN 16

#define TILED_TILE_ID(t) (t & 0x03ff)
#define TILED_TILE_H_FLIP(t) ((t >> 10) & 0x0001)
#define TILED_TILE_V_FLIP(t) ((t >> 11) & 0x0001)
#define TILED_TILE_PALETTE(t) ((t >> 12) & 0x000f)

typedef struct {
    uint8_t a: 4;
    uint8_t b: 4;
} TiledPixelPair4Bpp;

typedef TiledPixelPair4Bpp TiledRow4Bpp[4];

typedef TiledRow4Bpp TiledTile4Bpp[8];

uint8_t* tiledPixelPair4BppTo8Bpp(const TiledPixelPair4Bpp* indexed, int len);
void tiledPixelPair8BppFlip(const uint8_t* indexed, int len);
void tiledPixelPair4BppFlip(TiledPixelPair4Bpp* indexed, int len);
void tiledRgbFromTile4Bpp(uint8_t* rgb, const TiledTile4Bpp* indexed, int height, const uint16_t* palette);
void tiledWriteI8Bmp(const uint8_t* indexed, const uint16_t* palettes, int width, int height, const char* bmpFilename);
void tiledWriteI4Bmp(const TiledPixelPair4Bpp* indexed, const uint16_t* palettes, int width, int height, const char* bmpFilename);
void tiledWriteRgbBmp(const uint8_t* rgb, int width, int height, const char* bmpFilename);

#endif /* TILED_GRAPHICS_H */
