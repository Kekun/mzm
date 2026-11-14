#include <assert.h>
#include <stdlib.h>
#include "gba/display.h"
#include "tc_compression.h"
#include "tc_stream.h"
#include "tc_tile_layer.h"

TcTileLayer* tcTileLayerNew(int* data, uint8_t width, uint8_t height)
{
    TcTileLayer* tileLayer = malloc(sizeof(TcTileLayer));
    tileLayer->data = data;
    tileLayer->width = width;
    tileLayer->height = height;
    return tileLayer;
}

TcTileLayer* tcTileLayerNewFromLz77(const uint8_t* lz77)
{
    uint16_t* decomp;
    int* converted;
    uint8_t width, height;
    int length, size;

    switch (tcPeek32Le(&lz77[0])) {
    case BGCNT_SIZE_256x256:
        width = 32;
        height = 32;
        break;
    case BGCNT_SIZE_512x256:
        width = 64;
        height = 32;
        break;
    case BGCNT_SIZE_256x512:
        width = 32;
        height = 64;
        break;
    case BGCNT_SIZE_512x512: /* Unused */
    default:
        assert(false);
        break;
    }

    length = width * height;
    size = tcPeek16Le(&lz77[4 + 1]);
    assert(size == length * sizeof(uint16_t));
    decomp = calloc(length, sizeof(uint16_t));
    /* FIXME Check if the returned size is what we expect. */
    tcDecompLZ77(&lz77[4], (uint8_t*)decomp);

    converted = calloc(length, sizeof(int));
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            /* Tiles are stored in 32*32 blocks. */
            converted[x + y * width] = decomp[(x % 32) + (y + (x / 32) * 32) * 32];

    return tcTileLayerNew(converted, width, height);
}

TcTileLayer* tcTileLayerNewFromRle(const uint8_t* rle)
{
    uint16_t* decomp;
    int* converted;
    uint8_t width, height;
    int length;

    width = rle[0];
    height = rle[1];
    length = width * height;
    decomp = calloc(length, sizeof(*decomp));
    /* FIXME Check if the returned size is what we expect. */
    tcDecompRLE(&rle[2], (uint8_t*)decomp);

    converted = calloc(length, sizeof(int));
    for (int i = 0; i < length; i++)
        converted[i] = decomp[i];

    return tcTileLayerNew(converted, width, height);
}

void tcTileLayerAdd(TcTileLayer* tileLayer, int value)
{
    int length = tileLayer->width * tileLayer->height;
    for (int i = 0; i < length; i++)
        tileLayer->data[i] += value;
}

void tcTileLayerClear(TcTileLayer* tileLayer)
{
    free(tileLayer->data);
}

void tcTileLayerFree(TcTileLayer* tileLayer)
{
    tcTileLayerClear(tileLayer);
    free(tileLayer);
}
