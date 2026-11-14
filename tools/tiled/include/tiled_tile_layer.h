#ifndef TILED_TILE_LAYER_H
#define TILED_TILE_LAYER_H

#include <stdint.h>

#include "tiled_autocleanup.h"

typedef struct {
    int* data;
    uint8_t width;
    uint8_t height;
} TiledTileLayer;

TiledTileLayer* tiledTileLayerNew(int* data, uint8_t width, uint8_t height);
TiledTileLayer* tiledTileLayerNewFromLz77(const uint8_t* lz77);
TiledTileLayer* tiledTileLayerNewFromRle(const uint8_t* rle);
void tiledTileLayerAdd(TiledTileLayer* tileLayer, int value);
void tiledTileLayerClear(TiledTileLayer* tileLayer);
void tiledTileLayerFree(TiledTileLayer* tileLayer);

TILED_AUTO_DEFINE(TiledTileLayer, tiledTileLayerFree)

#endif /* TILED_TILE_LAYER_H */
