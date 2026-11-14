#ifndef TC_TEMPLATE_H
#define TC_TEMPLATE_H

#include "tc_data.h"
#include "tc_tile_layer.h"

struct TcTileset {
    int firstgid;
    const char* source;
};

void tcWriteBackground(const char* tmjPath,
                       const TcBackground* background,
                       const char* tilesetRelPath);

void tcWriteRoomTmj(const char* tmjPath,
                    const TcData* data,
                    const TcRoom* room,
                    const struct TcTileset* tilesets,
                    int tilesetsCount);

void tcWriteGimpPalette(const char* gplPath,
                        const char* const* colors,
                        int colorsCount);

void tcWriteTileset(const char* tmjPath,
                    const TcTileLayer* tilemapLayer,
                    const char* backgroupGraphicsRelPath,
                    const char* foregroupGraphicsRelPath,
                    const char* paletteRelPath,
                    int rows);

void tcWriteTilemapTsj(const char* tsjPath,
                       const char* imageFilename,
                       const char* tilesetName,
                       int rows);

#endif /* TC_TEMPLATE_H */
