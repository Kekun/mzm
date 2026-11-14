#include <stdlib.h>
#include "tiled_graphics.h"
#include "tiled_io.h"
#include "tiled_stream.h"

uint8_t* tiledPixelPair4BppTo8Bpp(const TiledPixelPair4Bpp* indexed, int len)
{
    uint8_t* converted = malloc(len * 2);

    for (int i = 0, j = 0; i < len; i++) {
        converted[j++] = indexed[i].a;
        converted[j++] = indexed[i].b;
    }

    return converted;
}

void tiledPixelPair4BppFlip(TiledPixelPair4Bpp* indexed, int len)
{
    for (int i = 0; i < len; i++) {
        uint8_t tmp = indexed[i].a;
        indexed[i].a = indexed[i].b;
        indexed[i].b = tmp;
    }
}

void tiledRgbFromTile4Bpp(uint8_t* rgb, const TiledTile4Bpp* indexed, int height, const uint16_t* palette)
{
    const int width = 8;

    for (int y = 0; y < height; y++)
    {
        int tile = y / 8;
        int row = y % 8;

        for (int x = 0; x < width; x++)
        {
            TiledPixelPair4Bpp pixelPair = indexed[tile][row][(x % 8) / 2];
            uint8_t pixel = x % 2 == 0 ? pixelPair.a : pixelPair.b;
            uint16_t color = tiledFrom16Le(palette[pixel]);
            tiledWrite8(&rgb, TILED_BLUE(color) << 3);
            tiledWrite8(&rgb, TILED_GREEN(color) << 3);
            tiledWrite8(&rgb, TILED_RED(color) << 3);
        }
    }
}

const int BMP_FILE_HEADER_SIZE = 14;
const int BMP_INFO_HEADER_SIZE = 40;
const int BMP_COLORS_COUNT_I4 = 16;
const int BMP_COLORS_COUNT_I8 = 16;
const int BMP_COLORS_COUNT_RGB = 0;
const int BMP_COLOR_TABLE_SIZE_I4 = 4 * BMP_COLORS_COUNT_I4;
const int BMP_COLOR_TABLE_SIZE_I8 = 4 * BMP_COLORS_COUNT_I8;
const uint16_t BMP_BITS_PER_PIXEL_I4 = 4;
const uint16_t BMP_BYTES_PER_PIXEL_I8 = 1;
const uint16_t BMP_BITS_PER_PIXEL_I8 = BMP_BYTES_PER_PIXEL_I8 * 8;
const uint16_t BMP_BYTES_PER_PIXEL_RGB = 3;
const uint16_t BMP_BITS_PER_PIXEL_RGB = BMP_BYTES_PER_PIXEL_RGB * 8;
const uint32_t BMP_RES_UNSPECIFIED = 0;
const uint32_t BMP_ALL_COLORS_IMPORTANT = 0;

static void tiledWriteI4BmpFileHeader(uint8_t* bmp, int stride, int height)
{
    uint16_t reserved1 = 0;
    uint16_t reserved2 = 0;

    tiledWrite8(&bmp, 'B');
    tiledWrite8(&bmp, 'M');
    tiledWrite32Le(&bmp, BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE + BMP_COLOR_TABLE_SIZE_I4 + (stride * height));
    tiledWrite16Le(&bmp, reserved1);
    tiledWrite16Le(&bmp, reserved2);
    tiledWrite32Le(&bmp, BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE + BMP_COLOR_TABLE_SIZE_I4);
}

static void tiledWriteI4BmpInfoHeader(uint8_t* bmp, int width, int height)
{
    uint16_t colorPlanesCount = 1;
    uint16_t bpp = BMP_BITS_PER_PIXEL_I4;
    uint32_t compression = 0;
    uint32_t imageSize = width * height;
    uint32_t hRes = BMP_RES_UNSPECIFIED;
    uint32_t vRes = BMP_RES_UNSPECIFIED;
    uint32_t colorsCount = BMP_COLORS_COUNT_I4;
    uint32_t importantColorsCount = colorsCount;

    tiledWrite32Le(&bmp, BMP_INFO_HEADER_SIZE);
    tiledWrite32Le(&bmp, width);
    tiledWrite32Le(&bmp, height);
    tiledWrite16Le(&bmp, colorPlanesCount);
    tiledWrite16Le(&bmp, bpp);
    tiledWrite32Le(&bmp, compression);
    tiledWrite32Le(&bmp, imageSize);
    tiledWrite32Le(&bmp, hRes);
    tiledWrite32Le(&bmp, vRes);
    tiledWrite32Le(&bmp, colorsCount);
    tiledWrite32Le(&bmp, importantColorsCount);
}

static void tiledWrite4BppPalette(uint8_t* colorTable, const uint16_t* palette, int colorsCount)
{
    for (int i = 0; i < colorsCount; i++) {
        uint16_t color = tiledFrom16Le(palette[i]);
        tiledWrite8(&colorTable, TILED_BLUE(color) << 3);
        tiledWrite8(&colorTable, TILED_GREEN(color) << 3);
        tiledWrite8(&colorTable, TILED_RED(color) << 3);
        tiledWrite8(&colorTable, 0);
    }
}

void tiledWriteI4Bmp(const TiledPixelPair4Bpp* indexed, const uint16_t* palette, int width, int height, const char* bmpFilename)
{
    int widthInBytes = width / 2;

    uint8_t padding[3] = {0, 0, 0};
    int paddingSize = (4 - (widthInBytes % 4)) % 4;
    int stride = (widthInBytes) + paddingSize;
    TILED_AUTO(FILE) file = NULL;
    uint8_t fileHeader[BMP_FILE_HEADER_SIZE];
    uint8_t infoHeader[BMP_INFO_HEADER_SIZE];
    uint8_t colorTable[BMP_COLOR_TABLE_SIZE_I4];

    tiledWriteI4BmpFileHeader(fileHeader, stride, height);
    tiledWriteI4BmpInfoHeader(infoHeader, width, height);
    tiledWrite4BppPalette(colorTable, palette, BMP_COLORS_COUNT_I4);

    file = fopen(bmpFilename, "wb");

    fwrite(fileHeader, 1, BMP_FILE_HEADER_SIZE, file);
    fwrite(infoHeader, 1, BMP_INFO_HEADER_SIZE, file);
    fwrite(colorTable, 1, BMP_COLOR_TABLE_SIZE_I4, file);

    for (int y = 0; y < height; y++)
    {
        /* BMP stores pixels bottom-up. */
        int flippedY = height - 1 - y;
        fwrite(indexed + (flippedY * widthInBytes), 1, widthInBytes, file);
        fwrite(padding, 1, paddingSize, file);
    }
}

static void tiledWriteI8BmpFileHeader(uint8_t* bmp, int stride, int height)
{
    uint16_t reserved1 = 0;
    uint16_t reserved2 = 0;

    tiledWrite8(&bmp, 'B');
    tiledWrite8(&bmp, 'M');
    tiledWrite32Le(&bmp, BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE + BMP_COLOR_TABLE_SIZE_I8 + (stride * height));
    tiledWrite16Le(&bmp, reserved1);
    tiledWrite16Le(&bmp, reserved2);
    tiledWrite32Le(&bmp, BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE + BMP_COLOR_TABLE_SIZE_I8);
}

static void tiledWriteI8BmpInfoHeader(uint8_t* bmp, int width, int height)
{
    uint16_t colorPlanesCount = 1;
    uint16_t bpp = BMP_BITS_PER_PIXEL_I8;
    uint32_t compression = 0;
    uint32_t imageSize = width * height;
    uint32_t hRes = BMP_RES_UNSPECIFIED;
    uint32_t vRes = BMP_RES_UNSPECIFIED;
    uint32_t colorsCount = BMP_COLORS_COUNT_I8;
    uint32_t importantColorsCount = colorsCount;

    tiledWrite32Le(&bmp, BMP_INFO_HEADER_SIZE);
    tiledWrite32Le(&bmp, width);
    tiledWrite32Le(&bmp, height);
    tiledWrite16Le(&bmp, colorPlanesCount);
    tiledWrite16Le(&bmp, bpp);
    tiledWrite32Le(&bmp, compression);
    tiledWrite32Le(&bmp, imageSize);
    tiledWrite32Le(&bmp, hRes);
    tiledWrite32Le(&bmp, vRes);
    tiledWrite32Le(&bmp, colorsCount);
    tiledWrite32Le(&bmp, importantColorsCount);
}

void tiledWriteI8Bmp(const uint8_t* indexed, const uint16_t* palette, int width, int height, const char* bmpFilename)
{
    int widthInBytes = width * BMP_BYTES_PER_PIXEL_I8;

    uint8_t padding[3] = {0, 0, 0};
    int paddingSize = (4 - (widthInBytes % 4)) % 4;
    int stride = (widthInBytes) + paddingSize;
    TILED_AUTO(FILE) file = NULL;
    uint8_t fileHeader[BMP_FILE_HEADER_SIZE];
    uint8_t infoHeader[BMP_INFO_HEADER_SIZE];
    uint8_t colorTable[BMP_COLOR_TABLE_SIZE_I8];

    tiledWriteI8BmpFileHeader(fileHeader, stride, height);
    tiledWriteI8BmpInfoHeader(infoHeader, width, height);
    tiledWrite4BppPalette(colorTable, palette, BMP_COLORS_COUNT_I8);

    file = fopen(bmpFilename, "wb");

    fwrite(fileHeader, 1, BMP_FILE_HEADER_SIZE, file);
    fwrite(infoHeader, 1, BMP_INFO_HEADER_SIZE, file);
    fwrite(colorTable, 1, BMP_COLOR_TABLE_SIZE_I8, file);

    for (int y = 0; y < height; y++)
    {
        /* BMP stores pixels bottom-up. */
        int flippedY = height - 1 - y;
        fwrite(indexed + (flippedY * widthInBytes), 1, widthInBytes, file);
        fwrite(padding, 1, paddingSize, file);
    }
}

static void tiledWriteRgbBmpFileHeader(uint8_t* bmp, int stride, int height)
{
    uint16_t reserved1 = 0;
    uint16_t reserved2 = 0;

    tiledWrite8(&bmp, 'B');
    tiledWrite8(&bmp, 'M');
    tiledWrite32Le(&bmp, BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE + (stride * height));
    tiledWrite16Le(&bmp, reserved1);
    tiledWrite16Le(&bmp, reserved2);
    tiledWrite32Le(&bmp, BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE);
}

static void tiledWriteRgbBmpInfoHeader(uint8_t* bmp, int width, int height)
{
    uint16_t colorPlanesCount = 1;
    uint16_t bpp = BMP_BITS_PER_PIXEL_RGB;
    uint32_t compression = 0;
    uint32_t imageSize = 0;
    uint32_t hRes = BMP_RES_UNSPECIFIED;
    uint32_t vRes = BMP_RES_UNSPECIFIED;
    uint32_t colorsCount = BMP_COLORS_COUNT_RGB;
    uint32_t importantColorsCount = BMP_ALL_COLORS_IMPORTANT;

    tiledWrite32Le(&bmp, BMP_INFO_HEADER_SIZE);
    tiledWrite32Le(&bmp, width);
    tiledWrite32Le(&bmp, height);
    tiledWrite16Le(&bmp, colorPlanesCount);
    tiledWrite16Le(&bmp, bpp);
    tiledWrite32Le(&bmp, compression);
    tiledWrite32Le(&bmp, imageSize);
    tiledWrite32Le(&bmp, hRes);
    tiledWrite32Le(&bmp, vRes);
    tiledWrite32Le(&bmp, colorsCount);
    tiledWrite32Le(&bmp, importantColorsCount);
}

void tiledWriteRgbBmp(const uint8_t* rgb, int width, int height, const char* bmpFilename)
{
    int widthInBytes = width * BMP_BYTES_PER_PIXEL_RGB;

    uint8_t padding[3] = {0, 0, 0};
    int paddingSize = (4 - (widthInBytes % 4)) % 4;
    int stride = (widthInBytes) + paddingSize;
    TILED_AUTO(FILE) file = NULL;
    uint8_t fileHeader[BMP_FILE_HEADER_SIZE];
    uint8_t infoHeader[BMP_INFO_HEADER_SIZE];

    tiledWriteRgbBmpFileHeader(fileHeader, stride, height);
    tiledWriteRgbBmpInfoHeader(infoHeader, width, height);

    file = fopen(bmpFilename, "wb");

    fwrite(fileHeader, 1, BMP_FILE_HEADER_SIZE, file);
    fwrite(infoHeader, 1, BMP_INFO_HEADER_SIZE, file);

    for (int y = 0; y < height; y++)
    {
        /* BMP stores pixels bottom-up. */
        int flippedY = height - 1 - y;
        fwrite(rgb + (flippedY * widthInBytes), BMP_BYTES_PER_PIXEL_RGB, width, file);
        fwrite(padding, 1, paddingSize, file);
    }
}
