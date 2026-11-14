#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "tc_autocleanup.h"
#include "tc_compression.h"
#include "tc_data.h"
#include "tc_graphics.h"
#include "tc_io.h"
#include "tc_macros.h"
#include "tc_stream.h"
#include "tc_template.h"
#include "tc_tile_layer.h"

#include "data/clipdata_types.h"
#include "data/common_pals.h"
#include "data/rooms_data.h"

#define TILED_DIR "tiled"
#define BACKGROUNDS_DIR TILED_DIR "/backgrounds"
#define ROOMS_DIR TILED_DIR "/rooms"
#define TILESETS_DIR TILED_DIR "/tilesets"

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
static void tcConvertArea(const TcArea* area)
{
    /* FIXME Move that to templates. */
    static const char* worldTemplate1 =
        "{\n"
        "    \"maps\": [\n";

    static const char* worldTemplate2 =
        "\n"
        "        {\n"
        "            \"fileName\": \"%s\",\n"
        "            \"x\": %d,\n"
        "            \"y\": %d\n"
        "        }";

    static const char* worldTemplate3 =
        "\n"
        "    ],\n"
        "    \"onlyShowAdjacentMaps\": false,\n"
        "    \"type\": \"world\"\n"
        "}";

    TC_AUTO(FILE) worldFile = NULL;
    TC_AUTOFREE char* areaDirname = NULL;
    TC_AUTOFREE char* worldPath = NULL;

    asprintf(&areaDirname, ROOMS_DIR "/%s", area->name);
    asprintf(&worldPath, ROOMS_DIR "/%s/%s.world", area->name, area->name);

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
        const TcRoom* room = &area->rooms[roomId];
        const int clipdataTilemapStartId = 1;
        const int clipdataTilemapSize = 175;
        const int regularTilemapStartId = clipdataTilemapStartId + clipdataTilemapSize;
        const int regularTilemapSize = 528;
        const int backgroundTilemapStartId = regularTilemapStartId + regularTilemapSize;
        TC_AUTOFREE char* tmjFilename = NULL;
        TC_AUTOFREE char* tmjPath = NULL;
        TC_AUTOFREE char* tilesetRelPath = NULL;
        struct TcTileset tilesets[2] = { 0 };
        int worldX = room->mapX * 240;
        int worldY = room->mapY * 160;

        asprintf(&tmjFilename, "%s_%d.tmj", area->name, roomId);
        asprintf(&tmjPath, ROOMS_DIR "/%s/%s", area->name, tmjFilename);

        if (room->bg0Layer) tcTileLayerAdd(room->bg0Layer, regularTilemapStartId);
        tcTileLayerAdd(room->bg1Layer, regularTilemapStartId);
        if (room->bg2Layer) tcTileLayerAdd(room->bg2Layer, regularTilemapStartId);
        /* FIXME Should be an image layer using room->bg3Name */
        /* tcTileLayerAdd(room->bg3Layer, backgroundTilemapStartId); */

        /* FIXME Ensure the tileset, palette or bgGraphics are always the same. */
        /* printf("%s: %s\n", tmjPath, room->bg3Name); */

        /* FIXME Extract u8 tileset, entry in sTilesetEntries */
        /* FIXME Extract BgProperty bg0Prop; */
        /* FIXME Extract BgProperty bg1Prop; */
        /* FIXME Extract BgProperty bg2Prop; */
        /* FIXME Extract BgProperty bg3Prop; */

        asprintf(&tilesetRelPath, "..\\/..\\/tilesets/tileset_%u.tsj", room->tilesetId);

        tilesets[0] = (struct TcTileset){ 1, "..\\/..\\/clipdata.tsj" };
        /* FIXME Set the right tileset */
        tilesets[1] = (struct TcTileset){ 176, tilesetRelPath };

        tcWriteRoomTmj(tmjPath, tcGetData(), room, tilesets, TC_LENGTHOF(tilesets));

        /* FIXME What is that? */
        /* bg3Name = tcGetBg3Name (room->pBg3Data); */
        /* printf("%s: tileset %u palette %p graphics %p\n", tcGetBg3Name (room->pBg3Data), room->tileset, sTilesetEntries[room->tileset].pPalette, sTilesetEntries[room->tileset].pBackgroundGraphics); */

        if (roomId != 0) fprintf(worldFile, ",");
        fprintf(worldFile, worldTemplate2, tmjFilename, worldX, worldY);
    }

    fprintf(worldFile, worldTemplate3);
}

static void tcConvertGraphics(const uint32_t* tilesetBackgroundGraphics, const uint16_t* palette, const char* bmpPath)
{
    const int width = 8;
    const uint8_t* lz77 = (const uint8_t*)tilesetBackgroundGraphics;
    int height;
    int tilesCount, size;
    TC_AUTOFREE TcTile4Bpp* indexed = NULL;
    TC_AUTOFREE uint8_t* converted = NULL;

    size = tcPeek16Le(&lz77[1]);

    tilesCount = size / sizeof(TcTile4Bpp);
    assert((size % sizeof(TcTile4Bpp)) == 0);

    height = tilesCount * 8;

    indexed = malloc(size);
    tcDecompLZ77(&lz77[0], (uint8_t*)indexed);

    /* Convert GBA 4bpp to BMP 8bpp */
    converted = tcPixelPair4BppTo8Bpp((TcPixelPair4Bpp*)indexed, size);

    tcWriteI8Bmp(converted, palette, width, height, bmpPath);
}

/* FIXME Merge with tcConvertGraphics somehow? */
static void tcConvertCommonTilesetGraphics(const uint8_t* tilesetBackgroundGraphics, const uint16_t* palettes, const char* tilesetName)
{
    const int width = 8;
    int height;
    int tilesCount, size = 4096;
    TC_AUTOFREE uint8_t* converted = NULL;
    TC_AUTOFREE char* bmpFilename = NULL;
    TC_AUTOFREE char* bmpPath = NULL;

    tilesCount = size / sizeof(TcTile4Bpp);
    assert((size % sizeof(TcTile4Bpp)) == 0);

    height = tilesCount * 8;

    /* Convert GBA 4bpp to BMP 8bpp */
    converted = tcPixelPair4BppTo8Bpp((TcPixelPair4Bpp*)tilesetBackgroundGraphics, size);

    asprintf(&bmpFilename, "%s.fg.bmp", tilesetName);
    asprintf(&bmpPath, TILESETS_DIR "/%s", bmpFilename);

    /* Use the second palette */
    /* tcWriteI4Bmp((TcPixelPair4Bpp*)indexed, &palettes[TC_PALETTE_LEN * 0], width, height, bmpPath); */
    /* FIXME Also write the doors palette. */
    tcWriteI8Bmp(converted, &palettes[TC_PALETTE_LEN * 0], width, height, bmpPath);
}

static void tcConvertPalette(const uint16_t* colors, int colorsCount, const char* paletteName)
{
    TC_AUTOFREE char* palPath = NULL;
    TC_AUTOFREE char** colorsConverted = NULL;

    asprintf(&palPath, TILESETS_DIR "/%s.gpl", paletteName);

    colorsConverted = calloc(colorsCount, sizeof(char*));

    for (int i = 0; i < colorsCount; i++)
    {
        uint8_t red = TC_RED(colors[i]) << 3;
        uint8_t green = TC_GREEN(colors[i]) << 3;
        uint8_t blue = TC_BLUE(colors[i]) << 3;
        asprintf(&colorsConverted[i], "%d %d %d Untitled", red, green, blue);
    }

    tcWriteGimpPalette(palPath, (const char* const*)colorsConverted, colorsCount);

    for (int i = 0; i < colorsCount; i++) free(colorsConverted[i]);
}

static int tcConvertTilesetTilemapTile(uint16_t tile)
{
    /* The lower 4 bits are for the palette. */
    int converted = (TC_TILE_ID(tcFrom16Le(tile)) << 4) + TC_TILE_PALETTE(tcFrom16Le(tile));
    if (TC_TILE_H_FLIP(tile))
        converted += 0x80000000;
    if (TC_TILE_V_FLIP(tile))
        converted += 0x40000000;
    return converted;
}

static void tcConvertTilesetTilemap(const uint8_t* tilesetTilemap, int heightInBlocks, const char* tilesetName)
{
    TC_AUTO(TcTileLayer) tilemapLayer = NULL;
    const int widthInBlocks = 16;
    const int widthInTiles = widthInBlocks * 2;
    const int heightInTiles = heightInBlocks * 2;
    const int blocksCount = widthInBlocks * heightInBlocks;
    /* Skip some 16 bits value at the start. */
    /* FIXME What is that value we skip? */
    const uint16_t* tilemap = (const uint16_t*)(tilesetTilemap + 2);
    TC_AUTOFREE int* converted = NULL;
    TC_AUTOFREE char* tilsetFilename = NULL;
    TC_AUTOFREE char* tilsetPath = NULL;
    TC_AUTOFREE char* tilemapTsjFilename = NULL;
    TC_AUTOFREE char* tilemapTsjPath = NULL;
    TC_AUTOFREE char* backgroupGraphicsRelPath = NULL;
    TC_AUTOFREE char* foregroupGraphicsRelPath = NULL;
    TC_AUTOFREE char* paletteRelPath = NULL;
    struct TcTileset tileset = { 0 };

    converted = calloc(blocksCount * 4, sizeof(*converted));

    for (int blockY = 0; blockY < heightInBlocks; blockY++) {
        for (int blockX = 0; blockX < widthInBlocks; blockX++) {
            /* Each block has 4 tiles. */
            const uint16_t* blockTilemap = &tilemap[(blockX + blockY * widthInBlocks) * 4];
            int tileX = blockX * 2;
            int tileY = blockY * 2;
            /* Add 1 as 0 is the lack of tile. */
            /* FIXME Add the flip and palette information too */
            converted[(tileX + 0) + (tileY + 0) * widthInTiles] = tcConvertTilesetTilemapTile(blockTilemap[0]);
            converted[(tileX + 1) + (tileY + 0) * widthInTiles] = tcConvertTilesetTilemapTile(blockTilemap[1]);
            converted[(tileX + 0) + (tileY + 1) * widthInTiles] = tcConvertTilesetTilemapTile(blockTilemap[2]);
            converted[(tileX + 1) + (tileY + 1) * widthInTiles] = tcConvertTilesetTilemapTile(blockTilemap[3]);
        }
    }

    tilemapLayer = tcTileLayerNew(tcStealPtr(&converted), widthInTiles, heightInTiles);

    asprintf(&tilsetFilename, "%s.mts", tilesetName);
    asprintf(&tilsetPath, TILESETS_DIR "/%s", tilsetFilename);
    asprintf(&tilemapTsjFilename, "%s.tsj", tilesetName);
    asprintf(&tilemapTsjPath, TILESETS_DIR "/%s", tilemapTsjFilename);
    asprintf(&backgroupGraphicsRelPath, "%s.bg.bmp", tilesetName);
    asprintf(&foregroupGraphicsRelPath, "%s.fg.bmp", tilesetName);
    asprintf(&paletteRelPath, "%s.gpl", tilesetName);

    tcWriteTileset(tilsetPath, tilemapLayer, backgroupGraphicsRelPath, foregroupGraphicsRelPath, paletteRelPath, heightInBlocks);
    tcWriteTilemapTsj(tilemapTsjPath, tilsetFilename, tilesetName, heightInBlocks);
}

int main()
{
    const TcData* data = tcGetData();

    /* FIXME Check the returned error. */
    mkdir(TILED_DIR, 0755);

    /* FIXME Check the returned error. */
    mkdir(BACKGROUNDS_DIR, 0755);
    /* FIXME Check the returned error. */
    mkdir(ROOMS_DIR, 0755);
    /* FIXME Check the returned error. */
    mkdir(TILESETS_DIR, 0755);

    tcConvertPalette(sCommonTilesPal, TC_LENGTHOF(sCommonTilesPal), "default_common");
    tcConvertPalette(sDoorTransitionPal, TC_LENGTHOF(sDoorTransitionPal), "default_doors");

    /* FIXME Store the tileset and palette in the data. */
    tcConvertCommonTilesetGraphics(sCommonTilesGfx, sCommonTilesPal, "tileset_common");

    /* FIXME Store the tilesets in the data. */
    /* Convert tilesets, including their blocks tilemap, graphics and palette. */
    for (int i = 0; i < TC_LENGTHOF(sTilesetEntries); i++)
    {
        const struct TilesetEntry* tileset = &sTilesetEntries[i];
        TC_AUTOFREE char* tilesetName = NULL;
        TC_AUTOFREE char* backgroundGraphicsBmpPath = NULL;
        TC_AUTOFREE char* foregroundGraphicsBmpPath = NULL;

        asprintf(&tilesetName, "tileset_%d", i);
        asprintf(&backgroundGraphicsBmpPath, TILESETS_DIR "/%s.bg.bmp", tilesetName);
        asprintf(&foregroundGraphicsBmpPath, TILESETS_DIR "/%s.fg.bmp", tilesetName);

        tcConvertPalette(tileset->pPalette, 14 * 16, tilesetName);
        tcConvertGraphics(tileset->pBackgroundGraphics, &tileset->pPalette[TC_PALETTE_LEN * 6], backgroundGraphicsBmpPath);
        tcConvertGraphics(tileset->pTileGraphics, &tileset->pPalette[TC_PALETTE_LEN * 1], foregroundGraphicsBmpPath);
        tcConvertTilesetTilemap(tileset->pTilemap, tilemapHeight[i], tilesetName);
        /* FIXME Extract tileset->animatedTileset (uint8_t). */
        /* FIXME Extract tileset->animatedPalette (uint8_t). */
    }

    /* Convert backgrounds. */
    for (int i = 0; i < data->backgroundsCount; i++)
    {
        const TcBackground* background = &data->backgrounds[i];
        TC_AUTOFREE char* backgroundPath = NULL;
        TC_AUTOFREE char* tilesetRelPath = NULL;

        asprintf(&backgroundPath, BACKGROUNDS_DIR "/%s.mbg", background->name);
        asprintf(&tilesetRelPath, "../tilesets/tileset_%d.mts", background->tilesetId);

        tcWriteBackground(backgroundPath, background, tilesetRelPath);
    }

    /* Convert the rooms. */
    for (int i = 0; i < data->areasCount; i++) {
        tcConvertArea(&data->areas[i]);
    }

    return 0;
}
