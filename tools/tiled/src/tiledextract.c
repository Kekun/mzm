#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "tiled_autocleanup.h"
#include "tiled_compression.h"
#include "tiled_data.h"
#include "tiled_graphics.h"
#include "tiled_io.h"
#include "tiled_macros.h"
#include "tiled_stream.h"
#include "tiled_template.h"
#include "tiled_tile_layer.h"

#include "data/clipdata_types.h"
#include "data/common_pals.h"
#include "data/rooms_data.h"

/* FIXME Clean that up */
/* MAKE_ENUM(u8, BgLayer) { */
/*     BG_LAYER_EFFECT, */
/*     BG_LAYER_FOREGROUND, */
/*     BG_LAYER_BACKGROUND, */
/*     BG_LAYER_SCENERY, */
/* }; */

/* FIXME Clean that up */
/* EFFECT_LAYER_POSITION_ABOVE_SCENERY */
/* EFFECT_LAYER_POSITION_ABOVE_BACKGROUND */
/* EFFECT_LAYER_POSITION_ABOVE_SAMUS */
/* EFFECT_LAYER_POSITION_ABOVE_FOREGROUND */

/* FIXME Clean that up */
/* Background layer 3 is the background at the very back.
 * Background layer 2 is the middleground behind Samus, it is optional.
 * Background layer 1 is the middleground before Samus.
 * Background layer 0 is for effects, its is optional and its position depends
 * on the need.
 */

/* FIXME Clean that up */
/* Background layers using LZ77-compression have one of the 4 native GBA
 * background sizes: 256×256, 512×256, 256×512, or 512×512. See the matching
 * BGCNT_SIZE_*` values. It is used for the scenery layer and for the effect
 * layer when it doesn't depend on the ground layers, e.g. for fog, lava or
 * darkness effects.
 * Background layers using RLE-compression can be freely sized and always match
 * the size of the room. It is used for the foreground and background layers,
 * and for the effect layer when it depends on the ground layers, e.g. to hide
 * or reveal part of the ground.
 */

/* FIXME Clean that up */
/* RLE-compressed backgrounds can have any size, they are typically for the
 * ground and foreground. */
/* LZ77-compressed backgrounds must have one of the valid GBA background sizes,
 * they are used for effect and background layers. */

/* Generates the area's rooms' `.tmj` files and the area's `.room` file. */
static void tiledConvertArea(const TiledArea* area)
{
    /* FIXME Move that to templates. */
    static const char* worldTemplate1 =
        "{\n"
        "    \"maps\": [\n";

    static const char* worldTemplate2 =
        "\n"
        "        {\n"
        "            \"fileName\": \"%s\\/%s\",\n"
        "            \"x\": %d,\n"
        "            \"y\": %d\n"
        "        }";

    static const char* worldTemplate3 =
        "\n"
        "    ],\n"
        "    \"onlyShowAdjacentMaps\": false,\n"
        "    \"type\": \"world\"\n"
        "}";

    TILED_AUTO(FILE) worldFile = NULL;
    TILED_AUTOFREE char* areaDirname = NULL;
    TILED_AUTOFREE char* worldPath = NULL;

    asprintf(&areaDirname, ROOMS_DIR "/%s", area->name);
    asprintf(&worldPath, ROOMS_DIR "/%s.world", area->name);

    /* FIXME Check the returned error. */
    mkdir(areaDirname, 0755);

    worldFile = fopen(worldPath, "w");
    if (worldFile == NULL) {
        perror("open failed");
        return;
    }

    fprintf(worldFile, worldTemplate1);

    for (int roomId = 0; roomId < area->roomsCount; roomId++)
    {
        const TiledRoom* room = &area->rooms[roomId];
        const int clipdataTilemapStartId = 1;
        const int clipdataTilemapSize = 175;
        const int regularTilemapStartId = clipdataTilemapStartId + clipdataTilemapSize;
        const int regularTilemapSize = 528;
        const int backgroundTilemapStartId = regularTilemapStartId + regularTilemapSize;
        TILED_AUTOFREE char* tmjFilename = NULL;
        TILED_AUTOFREE char* tmjPath = NULL;
        TILED_AUTOFREE char* tilesetRelPath = NULL;
        struct TiledTileset tilesets[2] = { 0 };
        int worldX = room->mapX * 240;
        int worldY = room->mapY * 160;

        asprintf(&tmjFilename, "%s_%d.tmj", area->name, roomId);
        asprintf(&tmjPath, ROOMS_DIR "/%s/%s", area->name, tmjFilename);

        if (room->bg0Layer) tiledTileLayerAdd(room->bg0Layer, regularTilemapStartId);
        tiledTileLayerAdd(room->bg1Layer, regularTilemapStartId);
        if (room->bg2Layer) tiledTileLayerAdd(room->bg2Layer, regularTilemapStartId);
        /* FIXME Should be an image layer using room->bg3Name */
        /* tiledTileLayerAdd(room->bg3Layer, backgroundTilemapStartId); */

        /* FIXME Ensure the tileset, palette or bgGraphics are always the same. */
        /* printf("%s: %s\n", tmjPath, room->bg3Name); */

        /* FIXME Extract u8 tileset, entry in sTilesetEntries */
        /* FIXME Extract BgProperty bg0Prop; */
        /* FIXME Extract BgProperty bg1Prop; */
        /* FIXME Extract BgProperty bg2Prop; */
        /* FIXME Extract BgProperty bg3Prop; */

        asprintf(&tilesetRelPath, "..\\/..\\/tilesets/tileset_%u.tsj", room->tilesetId);

        tilesets[0] = (struct TiledTileset){ 1, "..\\/..\\/clipdata.tsj" };
        /* FIXME Set the right tileset */
        tilesets[1] = (struct TiledTileset){ 176, tilesetRelPath };

        tiledWriteRoomTmj(tmjPath, tiledGetData(), room, tilesets, TILED_LENGTHOF(tilesets));

        /* FIXME What is that? */
        /* bg3Name = tiledGetBg3Name (room->pBg3Data); */
        /* printf("%s: tileset %u palette %p graphics %p\n", tiledGetBg3Name (room->pBg3Data), room->tileset, sTilesetEntries[room->tileset].pPalette, sTilesetEntries[room->tileset].pBackgroundGraphics); */

        if (roomId != 0) fprintf(worldFile, ",");
        fprintf(worldFile, worldTemplate2, area->name, tmjFilename, worldX, worldY);
    }

    fprintf(worldFile, worldTemplate3);
}

static void tiledConvertGraphics(const uint32_t* tilesetBackgroundGraphics, const uint16_t* palette, const char* bmpPath)
{
    const int width = 8;
    const uint8_t* lz77 = (const uint8_t*)tilesetBackgroundGraphics;
    int height;
    int tilesCount, size;
    TILED_AUTOFREE TiledTile4Bpp* indexed = NULL;
    TILED_AUTOFREE uint8_t* converted = NULL;

    size = tiledPeek16Le(&lz77[1]);

    tilesCount = size / sizeof(TiledTile4Bpp);
    assert((size % sizeof(TiledTile4Bpp)) == 0);

    height = tilesCount * 8;

    indexed = malloc(size);
    tiledDecompLZ77(&lz77[0], (uint8_t*)indexed);

    /* Convert GBA 4bpp to BMP 8bpp */
    converted = tiledPixelPair4BppTo8Bpp((TiledPixelPair4Bpp*)indexed, size);

    tiledWriteI8Bmp(converted, palette, width, height, bmpPath);
}

/* FIXME Merge with tiledConvertGraphics somehow? */
static void tiledConvertCommonTilesetGraphics(const uint8_t* tilesetBackgroundGraphics, const uint16_t* palettes, const char* tilesetName)
{
    const int width = 8;
    int height;
    int tilesCount, size = 4096;
    TILED_AUTOFREE uint8_t* converted = NULL;
    TILED_AUTOFREE char* bmpFilename = NULL;
    TILED_AUTOFREE char* bmpPath = NULL;

    tilesCount = size / sizeof(TiledTile4Bpp);
    assert((size % sizeof(TiledTile4Bpp)) == 0);

    height = tilesCount * 8;

    /* Convert GBA 4bpp to BMP 8bpp */
    converted = tiledPixelPair4BppTo8Bpp((TiledPixelPair4Bpp*)tilesetBackgroundGraphics, size);

    asprintf(&bmpFilename, "%s.fg.bmp", tilesetName);
    asprintf(&bmpPath, TILESETS_DIR "/%s", bmpFilename);

    /* Use the second palette */
    /* tiledWriteI4Bmp((TiledPixelPair4Bpp*)indexed, &palettes[TILED_PALETTE_LEN * 0], width, height, bmpPath); */
    /* FIXME Also write the doors palette. */
    tiledWriteI8Bmp(converted, &palettes[TILED_PALETTE_LEN * 0], width, height, bmpPath);
}

static void tiledConvertPalette(const uint16_t* colors, int colorsCount, const char* paletteName)
{
    TILED_AUTOFREE char* palPath = NULL;
    TILED_AUTOFREE char** colorsConverted = NULL;

    asprintf(&palPath, TILESETS_DIR "/%s.gpl", paletteName);

    colorsConverted = calloc(colorsCount, sizeof(char*));

    for (int i = 0; i < colorsCount; i++)
    {
        uint8_t red = TILED_RED(colors[i]) << 3;
        uint8_t green = TILED_GREEN(colors[i]) << 3;
        uint8_t blue = TILED_BLUE(colors[i]) << 3;
        asprintf(&colorsConverted[i], "%d %d %d Untitled", red, green, blue);
    }

    tiledWriteGimpPalette(palPath, (const char* const*)colorsConverted, colorsCount);

    for (int i = 0; i < colorsCount; i++) free(colorsConverted[i]);
}

static int tiledConvertTilesetTilemapTile(uint16_t tile)
{
    /* The lower 4 bits are for the palette. */
    int converted = (TILED_TILE_ID(tiledFrom16Le(tile)) << 4) + TILED_TILE_PALETTE(tiledFrom16Le(tile));
    if (TILED_TILE_H_FLIP(tile))
        converted += 0x80000000;
    if (TILED_TILE_V_FLIP(tile))
        converted += 0x40000000;
    return converted;
}

static void tiledConvertTilesetTilemap(const uint8_t* tilesetTilemap, int heightInBlocks, const char* tilesetName)
{
    TILED_AUTO(TiledTileLayer) tilemapLayer = NULL;
    const int widthInBlocks = 16;
    const int widthInTiles = widthInBlocks * 2;
    const int heightInTiles = heightInBlocks * 2;
    const int blocksCount = widthInBlocks * heightInBlocks;
    /* Skip some 16 bits value at the start. */
    /* FIXME What is that value we skip? */
    const uint16_t* tilemap = (const uint16_t*)(tilesetTilemap + 2);
    TILED_AUTOFREE int* converted = NULL;
    TILED_AUTOFREE char* tilsetFilename = NULL;
    TILED_AUTOFREE char* tilsetPath = NULL;
    TILED_AUTOFREE char* tilemapTsjFilename = NULL;
    TILED_AUTOFREE char* tilemapTsjPath = NULL;
    TILED_AUTOFREE char* backgroupGraphicsRelPath = NULL;
    TILED_AUTOFREE char* foregroupGraphicsRelPath = NULL;
    TILED_AUTOFREE char* paletteRelPath = NULL;
    struct TiledTileset tileset = { 0 };

    converted = calloc(blocksCount * 4, sizeof(*converted));

    for (int blockY = 0; blockY < heightInBlocks; blockY++) {
        for (int blockX = 0; blockX < widthInBlocks; blockX++) {
            /* Each block has 4 tiles. */
            const uint16_t* blockTilemap = &tilemap[(blockX + blockY * widthInBlocks) * 4];
            int tileX = blockX * 2;
            int tileY = blockY * 2;
            /* Add 1 as 0 is the lack of tile. */
            /* FIXME Add the flip and palette information too */
            converted[(tileX + 0) + (tileY + 0) * widthInTiles] = tiledConvertTilesetTilemapTile(blockTilemap[0]);
            converted[(tileX + 1) + (tileY + 0) * widthInTiles] = tiledConvertTilesetTilemapTile(blockTilemap[1]);
            converted[(tileX + 0) + (tileY + 1) * widthInTiles] = tiledConvertTilesetTilemapTile(blockTilemap[2]);
            converted[(tileX + 1) + (tileY + 1) * widthInTiles] = tiledConvertTilesetTilemapTile(blockTilemap[3]);
        }
    }

    tilemapLayer = tiledTileLayerNew(tiledStealPtr(&converted), widthInTiles, heightInTiles);

    asprintf(&tilsetFilename, "%s.mts", tilesetName);
    asprintf(&tilsetPath, TILESETS_DIR "/%s", tilsetFilename);
    asprintf(&tilemapTsjFilename, "%s.tsj", tilesetName);
    asprintf(&tilemapTsjPath, TILESETS_DIR "/%s", tilemapTsjFilename);
    asprintf(&backgroupGraphicsRelPath, "%s.bg.bmp", tilesetName);
    asprintf(&foregroupGraphicsRelPath, "%s.fg.bmp", tilesetName);
    asprintf(&paletteRelPath, "%s.gpl", tilesetName);

    tiledWriteTileset(tilsetPath, tilemapLayer, backgroupGraphicsRelPath, foregroupGraphicsRelPath, paletteRelPath, heightInBlocks);
    tiledWriteTilemapTsj(tilemapTsjPath, tilsetFilename, tilesetName, heightInBlocks);
}

int main(void)
{
    const TiledData* data = tiledGetData();

    /* FIXME Check the returned error. */
    mkdir(TILED_DIR, 0755);

    /* FIXME Check the returned error. */
    mkdir(BACKGROUNDS_DIR, 0755);
    /* FIXME Check the returned error. */
    mkdir(ROOMS_DIR, 0755);
    /* FIXME Check the returned error. */
    mkdir(TILESETS_DIR, 0755);

    tiledConvertPalette(sCommonTilesPal, TILED_LENGTHOF(sCommonTilesPal), "default_common");
    tiledConvertPalette(sDoorTransitionPal, TILED_LENGTHOF(sDoorTransitionPal), "default_doors");

    /* FIXME Store the tileset and palette in the data. */
    tiledConvertCommonTilesetGraphics(sCommonTilesGfx, sCommonTilesPal, "tileset_common");

    /* FIXME Store the tilesets in the data. */
    /* Convert tilesets, including their blocks tilemap, graphics and palette. */
    for (int i = 0; i < TILED_LENGTHOF(sTilesetEntries); i++)
    {
        const struct TilesetEntry* tileset = &sTilesetEntries[i];
        TILED_AUTOFREE char* tilesetName = NULL;
        TILED_AUTOFREE char* backgroundGraphicsBmpPath = NULL;
        TILED_AUTOFREE char* foregroundGraphicsBmpPath = NULL;

        asprintf(&tilesetName, "tileset_%d", i);
        asprintf(&backgroundGraphicsBmpPath, TILESETS_DIR "/%s.bg.bmp", tilesetName);
        asprintf(&foregroundGraphicsBmpPath, TILESETS_DIR "/%s.fg.bmp", tilesetName);

        tiledConvertPalette(tileset->pPalette, 14 * 16, tilesetName);
        tiledConvertGraphics(tileset->pBackgroundGraphics, &tileset->pPalette[TILED_PALETTE_LEN * 6], backgroundGraphicsBmpPath);
        tiledConvertGraphics(tileset->pTileGraphics, &tileset->pPalette[TILED_PALETTE_LEN * 1], foregroundGraphicsBmpPath);
        tiledConvertTilesetTilemap(tileset->pTilemap, tilemapHeight[i], tilesetName);
        /* FIXME Extract tileset->animatedTileset (uint8_t). */
        /* FIXME Extract tileset->animatedPalette (uint8_t). */
    }

    /* Convert backgrounds. */
    for (int i = 0; i < data->backgroundsCount; i++)
    {
        const TiledBackground* background = &data->backgrounds[i];
        TILED_AUTOFREE char* backgroundPath = NULL;
        TILED_AUTOFREE char* tilesetRelPath = NULL;

        asprintf(&backgroundPath, BACKGROUNDS_DIR "/%s.mbg", background->name);
        asprintf(&tilesetRelPath, "../tilesets/tileset_%d.mts", background->tilesetId);

        tiledWriteBackground(backgroundPath, background, tilesetRelPath);
    }

    /* Convert the rooms. */
    for (int i = 0; i < data->areasCount; i++) {
        tiledConvertArea(&data->areas[i]);
    }

    return 0;
}
