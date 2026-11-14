#ifndef TILED_TEMPLATE_H
#define TILED_TEMPLATE_H

#include "tiled_data.h"
#include "tiled_tile_layer.h"

struct TiledTileset {
    int firstgid;
    const char* source;
};

void tiledWriteBackground(const char* tmjPath,
                       const TiledBackground* background,
                       const char* tilesetRelPath);

void tiledWriteRoomTmj(const char* tmjPath,
                    const TiledData* data,
                    const TiledRoom* room,
                    const struct TiledTileset* tilesets,
                    int tilesetsCount);

void tiledWriteGimpPalette(const char* gplPath,
                        const char* const* colors,
                        int colorsCount);

void tiledWriteTileset(const char* tmjPath,
                    const TiledTileLayer* tilemapLayer,
                    const char* backgroupGraphicsRelPath,
                    const char* foregroupGraphicsRelPath,
                    const char* paletteRelPath,
                    int rows);

void tiledWriteTilemapTsj(const char* tsjPath,
                       const char* imageFilename,
                       const char* tilesetName,
                       int rows);

#endif /* TILED_TEMPLATE_H */
