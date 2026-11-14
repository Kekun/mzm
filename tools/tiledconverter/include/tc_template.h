#ifndef TC_TEMPLATE_H
#define TC_TEMPLATE_H

#include "tc_data.h"
#include "tc_tile_layer.h"

struct TcTileset {
    int firstgid;
    const char* source;
};

void tcWriteRoomTmj(const char* tmjPath,
                    const TcRoom* room,
                    const struct TcTileset* tilesets,
                    int tilesetsCount);

void tcWritePalettes(const char* mzmpalPath,
                     const char* const* palettes,
                     int palettesCount);

void tcWriteBlockset(const char* tmjPath,
                     const TcTileLayer* tilemapLayer,
                     const struct TcTileset* tilesets,
                     int tilesetsCount,
                     const char* const* palettes,
                     int rows);

void tcWriteTilemapTsj(const char* tsjPath,
                       const char* imageFilename,
                       const char* tilesetName,
                       int rows);

#endif /* TC_TEMPLATE_H */
