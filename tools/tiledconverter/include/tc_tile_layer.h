#ifndef TC_TILE_LAYER_H
#define TC_TILE_LAYER_H

#include <stdint.h>

#include "tc_autocleanup.h"

typedef struct {
    int* data;
    uint8_t width;
    uint8_t height;
} TcTileLayer;

TcTileLayer* tcTileLayerNew(int* data, uint8_t width, uint8_t height);
TcTileLayer* tcTileLayerNewFromLz77(const uint8_t* lz77);
TcTileLayer* tcTileLayerNewFromRle(const uint8_t* rle);
void tcTileLayerAdd(TcTileLayer* tileLayer, int value);
void tcTileLayerClear(TcTileLayer* tileLayer);
void tcTileLayerFree(TcTileLayer* tileLayer);

TC_AUTO_DEFINE(TcTileLayer, tcTileLayerFree)

#endif /* TC_TILE_LAYER_H */
