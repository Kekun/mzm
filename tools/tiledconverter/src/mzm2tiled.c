#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "tc_autocleanup.h"
#include "tc_compression.h"
#include "tc_data.h"
#include "tc_enum_nick.h"
#include "tc_graphics.h"
#include "tc_io.h"
#include "tc_macros.h"
#include "tc_stream.h"
#include "tc_template.h"
#include "tc_tile_layer.h"

#include "data/clipdata_data.h"
#include "data/clipdata_types.h"
#include "data/common_pals.h"
#include "data/default_background_data.h"
#include "data/rooms/brinstar_rooms_data.h"
#include "data/rooms/chozodia_rooms_data.h"
#include "data/rooms/crateria_rooms_data.h"
#include "data/rooms/kraid_rooms_data.h"
#include "data/rooms/norfair_rooms_data.h"
#include "data/rooms/ridley_rooms_data.h"
#include "data/rooms/tourian_rooms_data.h"
#include "data/rooms_data.h"
#include "data/tilesets/tilesets_set1.h"

#define TILED_DIR "tiled"
#define ROOMS_DIR TILED_DIR "/rooms"
#define TILESETS_DIR TILED_DIR "/tilesets"

struct TcBg3Entry {
    const u8* bg3Data;
    const char* bg3Name;
};

const struct TcBg3Entry sBg3Entries[] = {
    { sBg3_Empty, "empty_bg3" },
    { sBrinstar_Bg3_0, "brinstar_bg3_0" },
    { sBrinstar_Bg3_1, "brinstar_bg3_1" },
    { sBrinstar_Bg3_2, "brinstar_bg3_2" },
    { sBrinstar_Bg3_3, "brinstar_bg3_3" },
    { sBrinstar_Bg3_4, "brinstar_bg3_4" },
    { sBrinstar_Bg3_5, "brinstar_bg3_5" },
    { sBrinstar_Bg3_6, "brinstar_bg3_6" },
    { sBrinstar_Bg3_7, "brinstar_bg3_7" },
    { sBrinstar_Bg3_8, "brinstar_bg3_8" },
    { sBrinstar_Bg3_9, "brinstar_bg3_9" },
    { sBrinstar_Bg3_10, "brinstar_bg3_10" },
    { sKraid_Bg3_0, "kraid_bg3_0" },
    { sKraid_Bg3_1, "kraid_bg3_1" },
    { sKraid_Bg3_2, "kraid_bg3_2" },
    { sKraid_Bg3_3, "kraid_bg3_3" },
    { sKraid_Bg3_4, "kraid_bg3_4" },
    { sNorfair_Bg3_0, "norfair_bg3_0" },
    { sNorfair_Bg3_1, "norfair_bg3_1" },
    { sNorfair_Bg3_2, "norfair_bg3_2" },
    { sNorfair_Bg3_3, "norfair_bg3_3" },
    { sNorfair_Bg3_4, "norfair_bg3_4" },
    { sNorfair_Bg3_5, "norfair_bg3_5" },
    { sNorfair_Bg3_6, "norfair_bg3_6" },
    { sNorfair_Bg3_7, "norfair_bg3_7" },
    { sNorfair_Bg3_8, "norfair_bg3_8" },
    { sNorfair_Bg3_9, "norfair_bg3_9" },
    { sNorfair_Bg3_10, "norfair_bg3_10" },
    { sNorfair_Bg3_11, "norfair_bg3_11" },
    { sRidley_Bg3_0, "ridley_bg3_0" },
    { sRidley_Bg3_1, "ridley_bg3_1" },
    { sRidley_Bg3_2, "ridley_bg3_2" },
    { sRidley_Bg3_3, "ridley_bg3_3" },
    { sRidley_Bg3_4, "ridley_bg3_4" },
    { sRidley_Bg3_5, "ridley_bg3_5" },
    { sTourian_Bg3_0, "tourian_bg3_0" },
    { sTourian_Bg3_1, "tourian_bg3_1" },
    { sTourian_Bg3_2, "tourian_bg3_2" },
    { sTourian_Bg3_3, "tourian_bg3_3" },
    { sTourian_Bg3_4, "tourian_bg3_4" },
    { sTourian_Bg3_5, "tourian_bg3_5" },
    { sCrateria_Bg3_0, "crateria_bg3_0" },
    { sCrateria_Bg3_1, "crateria_bg3_1" },
    { sCrateria_Bg3_2, "crateria_bg3_2" },
    { sCrateria_Bg3_3, "crateria_bg3_3" },
    { sCrateria_Bg3_4, "crateria_bg3_4" },
    { sCrateria_Bg3_5, "crateria_bg3_5" },
    { sCrateria_Bg3_6, "crateria_bg3_6" },
    { sChozodia_Bg3_0, "chozodia_bg3_0" },
    { sChozodia_Bg3_1, "chozodia_bg3_1" },
    { sChozodia_Bg3_2, "chozodia_bg3_2" },
    { sChozodia_Bg3_3, "chozodia_bg3_3" },
    { sChozodia_Bg3_4, "chozodia_bg3_4" },
    { sChozodia_Bg3_5, "chozodia_bg3_5" },
    { sChozodia_Bg3_6, "chozodia_bg3_6" },
    { sChozodia_Bg3_7, "chozodia_bg3_7" },
    { sChozodia_Bg3_8, "chozodia_bg3_8" },
    { sChozodia_Bg3_9, "chozodia_bg3_9" },
    { sChozodia_Bg3_10, "chozodia_bg3_10" },
    { sChozodia_5_Bg3, "chozodia_5_bg3" },
    { sMapRoom_Bg3, "map_room_bg3" },
    { sSaveRoom_Bg3, "save_room_bg3" },
#ifdef DEBUG
    { sTest_Bg3, "test_bg3" },
#endif // DEBUG
};

const char* tmBg3FindName(const u8* bg3Data)
{
    for (int i = 0; i < TC_LENGTHOF(sBg3Entries); i++) {
        if (sBg3Entries[i].bg3Data == bg3Data)
            return sBg3Entries[i].bg3Name;
    }

    assert(false);

    return NULL;
}

/* MAKE_ENUM(u8, BgLayer) { */
/*     BG_LAYER_EFFECT, */
/*     BG_LAYER_FOREGROUND, */
/*     BG_LAYER_BACKGROUND, */
/*     BG_LAYER_SCENERY, */
/* }; */

/* EFFECT_LAYER_POSITION_ABOVE_SCENERY */
/* EFFECT_LAYER_POSITION_ABOVE_BACKGROUND */
/* EFFECT_LAYER_POSITION_ABOVE_SAMUS */
/* EFFECT_LAYER_POSITION_ABOVE_FOREGROUND */

/* Background layer 3 is the background at the very back.
 * Background layer 2 is the middleground behind Samus, it is optional.
 * Background layer 1 is the middleground before Samus.
 * Background layer 0 is for effects, its is optional and its position depends
 * on the need.
 */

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

/* RLE-compressed backgrounds can have any size, they are typically for . */
/* LZ77-compressed backgrounds must have one of the valid GBA background sizes, they are used for effect layers . */

/* Derived from RoomLoadBackgrounds() from src/room.c. */
static void tcConvertAreaRoom(const TcRoom* room, const char* tmjPath)
{
    const int clipdataTilemapStartId = 1;
    const int clipdataTilemapSize = 175;
    const int regularTilemapStartId = clipdataTilemapStartId + clipdataTilemapSize;
    const int regularTilemapSize = 528;
    const int backgroundTilemapStartId = regularTilemapStartId + regularTilemapSize;
    const char* bg3Name = NULL;
    struct TcTileset tilesets[2] = { 0 };
    TC_AUTOFREE char* tilesetRelPath = NULL;

    if (room->bg0Layer) tcTileLayerAdd(room->bg0Layer, regularTilemapStartId);
    tcTileLayerAdd(room->bg1Layer, regularTilemapStartId);
    if (room->bg2Layer) tcTileLayerAdd(room->bg2Layer, regularTilemapStartId);
    tcTileLayerAdd(room->bg3Layer, backgroundTilemapStartId);

    /* FIXME Ensure the tileset, palette or bgGraphics are always the same. */
    /* bg3Name = tmBg3FindName (room->room->pBg3Data); */

    /* FIXME Extract u8 tileset, entry in sTilesetEntries */
    /* FIXME Extract BgProperty bg0Prop; */
    /* FIXME Extract BgProperty bg1Prop; */
    /* FIXME Extract BgProperty bg2Prop; */
    /* FIXME Extract BgProperty bg3Prop; */

    /* FIXME Extract const struct SpriteSpawn* pDefaultSpriteLayer; */
    /* FIXME Extract u8 defaultSpriteset; */

    /* FIXME Extract u8 firstSpriteLayerEvent; */
    /* FIXME Extract const struct SpriteSpawn* pFirstSpriteLayer; */
    /* FIXME Extract u8 firstSpriteset; */

    /* FIXME Extract u8 secondSpriteLayerEvent; */
    /* FIXME Extract const struct SpriteSpawn* pSecondSpriteLayer; */
    /* FIXME Extract u8 secondSpriteset; */

    asprintf(&tilesetRelPath, "..\\/..\\/tilesets/tileset_%u.tm.tsj", room->tilesetId);

    tilesets[0] = (struct TcTileset){ 1, "..\\/..\\/clipdata.tsj" };
    /* FIXME Set the right tileset */
    tilesets[1] = (struct TcTileset){ 176, tilesetRelPath };

    tcWriteRoomTmj(tmjPath, room, tilesets, TC_LENGTHOF(tilesets));
}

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

    for (int room = 0; room < area->roomsCount; room++)
    {
        TC_AUTOFREE char* tmjFilename = NULL;
        TC_AUTOFREE char* tmjPath = NULL;
        int worldX = area->rooms[room].mapX * 240;
        int worldY = area->rooms[room].mapY * 160;

        asprintf(&tmjFilename, "%s_%d.tmj", area->name, room);
        asprintf(&tmjPath, ROOMS_DIR "/%s/%s", area->name, tmjFilename);

        tcConvertAreaRoom(&area->rooms[room], tmjPath);

        /* bg3Name = tmBg3FindName (area->rooms[room].pBg3Data); */
        /* printf("%s: tileset %u palette %p graphics %p\n", tmBg3FindName (area->rooms[room].pBg3Data), area->rooms[room].tileset, sTilesetEntries[area->rooms[room].tileset].pPalette, sTilesetEntries[area->rooms[room].tileset].pBackgroundGraphics); */

        if (room != 0) fprintf(worldFile, ",");
        fprintf(worldFile, worldTemplate2, tmjFilename, worldX, worldY);
    }

    fprintf(worldFile, worldTemplate3);
}

static void tcConvertTilesetPalette(const uint16_t* palettes, const char* palBmpFilename)
{
    const int colorsPerPalette = 16;
    const int palettesCount = 14;
    const int tileWidth = 8;
    const int tileHeight = 8;
    const int tilesCount = palettesCount;
    const int width = tileWidth * 1;
    const int height = tileHeight * tilesCount;
    const int rgbSizePerTile = tileWidth * tileHeight* 3;
    const int rgbSize = rgbSizePerTile * tilesCount;
    const TcTile4Bpp indexed[1] = {
        {
            { { 0x0, 0x0 }, { 0x1, 0x1 }, { 0x2, 0x2 }, { 0x3, 0x3 } },
            { { 0x0, 0x0 }, { 0x1, 0x1 }, { 0x2, 0x2 }, { 0x3, 0x3 } },
            { { 0x4, 0x4 }, { 0x5, 0x5 }, { 0x6, 0x6 }, { 0x7, 0x7 } },
            { { 0x4, 0x4 }, { 0x5, 0x5 }, { 0x6, 0x6 }, { 0x7, 0x7 } },
            { { 0x8, 0x8 }, { 0x9, 0x9 }, { 0xa, 0xa }, { 0xb, 0xb } },
            { { 0x8, 0x8 }, { 0x9, 0x9 }, { 0xa, 0xa }, { 0xb, 0xb } },
            { { 0xc, 0xc }, { 0xd, 0xd }, { 0xe, 0xe }, { 0xf, 0xf } },
            { { 0xc, 0xc }, { 0xd, 0xd }, { 0xe, 0xe }, { 0xf, 0xf } },
        }
    };
    TC_AUTOFREE uint8_t* rgb = NULL;

    rgb = malloc(rgbSize);

    for (int i = 0; i < palettesCount; i++) {
        tcRgbFromTile4Bpp(&rgb[rgbSizePerTile * i], indexed, tileHeight, &palettes[colorsPerPalette * i]);
    }

    tcWriteRgbBmp(rgb, width, height, palBmpFilename);
}

static void tcConvertTilesetGraphics(const uint32_t* tilesetBackgroundGraphics, const uint16_t* palettes, const char* tilesetName)
{
    const int width = 8;
    const uint8_t* lz77 = (const uint8_t*)tilesetBackgroundGraphics;
    int height;
    int tilesCount, size;
    TC_AUTOFREE TcTile4Bpp* indexed = NULL;
    TC_AUTOFREE uint8_t* converted = NULL;
    TC_AUTOFREE char* bmpFilename = NULL;
    TC_AUTOFREE char* bmpPath = NULL;

    size = tcPeek16Le(&lz77[1]);

    tilesCount = size / sizeof(TcTile4Bpp);
    assert((size % sizeof(TcTile4Bpp)) == 0);

    height = tilesCount * 8;

    indexed = malloc(size);
    tcDecompLZ77(&lz77[0], (uint8_t*)indexed);

    /* Convert GBA 4bpp to BMP 8bpp */
    converted = tcPixelPair4BppTo8Bpp((TcPixelPair4Bpp*)indexed, size);

    asprintf(&bmpFilename, "%s.bmp", tilesetName);
    asprintf(&bmpPath, TILESETS_DIR "/%s", bmpFilename);

    /* Use the second palette */
    /* tcWriteI4Bmp((TcPixelPair4Bpp*)indexed, &palettes[TC_PALETTE_LEN * 1], width, height, bmpPath); */
    tcWriteI8Bmp(converted, &palettes[TC_PALETTE_LEN * 1], width, height, bmpPath);
}

static void tcConvertPalettes(const uint16_t* palettes, int palettesCount, const char* palettesName)
{
    TC_AUTOFREE char* palPath = NULL;
    TC_AUTOFREE char** palettesConverted = NULL;
    int colorsCount = palettesCount * 16;

    asprintf(&palPath, TILESETS_DIR "/%s.pal.mzm", palettesName);

    palettesConverted = calloc(colorsCount, sizeof(char*));

    for (int i = 0; i < colorsCount; i++)
    {
        uint8_t red = TC_RED(palettes[i]) << 3;
        uint8_t green = TC_GREEN(palettes[i]) << 3;
        uint8_t blue = TC_BLUE(palettes[i]) << 3;
        /* The first color in each palette is transparent. */
        if (i % 16 == 0)
            asprintf(&palettesConverted[i], "#00%02x%02x%02x", red, green, blue);
        else
            asprintf(&palettesConverted[i], "#%02x%02x%02x", red, green, blue);
    }

    tcWritePalettes(palPath, (const char* const*)palettesConverted, palettesCount);

    for (int i = 0; i < colorsCount; i++) free(palettesConverted[i]);
}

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

    asprintf(&bmpFilename, "%s.bmp", tilesetName);
    asprintf(&bmpPath, TILESETS_DIR "/%s", bmpFilename);

    /* Use the second palette */
    /* tcWriteI4Bmp((TcPixelPair4Bpp*)indexed, &palettes[TC_PALETTE_LEN * 0], width, height, bmpPath); */
    /* FIXME Also write the doors palette. */
    tcWriteI8Bmp(converted, &palettes[TC_PALETTE_LEN * 0], width, height, bmpPath);
}

static void tcConvertTilesetBackgroundGraphics(const uint32_t* tilesetBackgroundGraphics, const char* tilesetName)
{
    const uint8_t* lz77 = (const uint8_t*)tilesetBackgroundGraphics;
    int size;
    TC_AUTOFREE uint16_t* decomp = NULL;
    TC_AUTO(FILE) file = NULL;

    size = tcPeek16Le(&lz77[1]);
    decomp = malloc(size);
    tcDecompLZ77(&lz77[0], (uint8_t*)decomp);

    /* file = fopen(filename, "w"); */

    /* fwrite(decomp, 1, size, file); */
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

static void tcConvertTilesetTilemap(const uint8_t* tilesetTilemap, int heightInBlocks, const uint16_t* palettes, const char* tilesetName)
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
    TC_AUTOFREE char* blocksetFilename = NULL;
    TC_AUTOFREE char* blocksetPath = NULL;
    TC_AUTOFREE char* tilemapTsjFilename = NULL;
    TC_AUTOFREE char* tilemapTsjPath = NULL;
    TC_AUTOFREE char* tilesetBmpFilename = NULL;
    struct TcTileset tilesets[1] = { 0 };
    char* palettesConverted[14 * 16] = { NULL };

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

    for (int i = 0; i < TC_LENGTHOF (palettesConverted); i++) {
        uint8_t red = TC_RED(palettes[i]) << 3;
        uint8_t green = TC_GREEN(palettes[i]) << 3;
        uint8_t blue = TC_BLUE(palettes[i]) << 3;
        /* The first color in each palette is transparent. */
        if (i % 16 == 0)
            asprintf(&palettesConverted[i], "#00%02x%02x%02x", red, green, blue);
        else
            asprintf(&palettesConverted[i], "#%02x%02x%02x", red, green, blue);
    }

    asprintf(&blocksetFilename, "%s.blk.mzm", tilesetName);
    asprintf(&blocksetPath, TILESETS_DIR "/%s", blocksetFilename);
    asprintf(&tilemapTsjFilename, "%s.tm.tsj", tilesetName);
    asprintf(&tilemapTsjPath, TILESETS_DIR "/%s", tilemapTsjFilename);
    asprintf(&tilesetBmpFilename, "%s.bmp", tilesetName);

    /* Starts at tile 192, shifted to take the palette IDs into account. */
    tilesets[0] = (struct TcTileset){ (192 << 4) + 1, tilesetBmpFilename };

    tcWriteBlockset(blocksetPath, tilemapLayer, tilesets, TC_LENGTHOF(tilesets), (const char * const*) palettesConverted, heightInBlocks);
    tcWriteTilemapTsj(tilemapTsjPath, blocksetFilename, tilesetName, heightInBlocks);

    for (int i = 0; i < TC_LENGTHOF (palettesConverted); i++) free(palettesConverted[i]);
}

static void tcConvertTilesets(const struct TilesetEntry* tileset, int tilesetsCount)
{
    tcConvertPalettes(sCommonTilesPal, TC_LENGTHOF(sCommonTilesPal) / 16, "default_common");
    tcConvertPalettes(sDoorTransitionPal, TC_LENGTHOF(sDoorTransitionPal) / 16, "default_doors");
    tcConvertCommonTilesetGraphics(sCommonTilesGfx, sCommonTilesPal, "tileset_common");

    for (int i = 0; i < tilesetsCount; i++)
    {
        TC_AUTOFREE char* tilesetName = NULL;
        TC_AUTOFREE char* palBmpFilename = NULL;

        asprintf(&tilesetName, "tileset_%d", i);
        asprintf(&palBmpFilename, TILESETS_DIR "/tileset_%d_pal.bmp", i);

        /* The actual 8x8 graphics tiles */
        /* FIXME Not decompressed correctly */
        tcConvertTilesetPalette(tileset[i].pPalette, palBmpFilename);
        tcConvertTilesetGraphics(tileset[i].pTileGraphics, tileset[i].pPalette, tilesetName);
        tcConvertTilesetBackgroundGraphics(tileset[i].pBackgroundGraphics, tilesetName);
        tcConvertTilesetTilemap(tileset[i].pTilemap, tilemapHeight[i], tileset[i].pPalette, tilesetName);

        /* struct TilesetEntry { */
        /*     const u32* pTileGraphics; // Seemingly always use LZ77 */
        /*     const u16* pPalette; */
        /*     const u32* pBackgroundGraphics; // Seemingly always use LZ77 */
        /*     const u8* pTilemap; */
        /*     u8 animatedTileset; */
        /*     u8 animatedPalette; */
        /* }; */

        /* .pTileGraphics = sTileset_8_Gfx, */
        /* .pPalette = sTileset_8_Pal, */
        /* .pBackgroundGraphics = sTileset_8_Bg_Gfx, */
        /* .pTilemap = sTileset_8_Tilemap, */
        /* .animatedTileset = 3, */
        /* .animatedPalette = 0 */

        /* CallLZ77UncompVram(entry.pTileGraphics, VRAM_BASE + 0x5800); */

        /* backgroundGfxSize = ((u8*)entry.pBackgroundGraphics)[2] << 8 | ((u8*)entry.pBackgroundGraphics)[1]; */
        /* CallLZ77UncompVram(entry.pBackgroundGraphics, VRAM_BASE + 0xfde0 - backgroundGfxSize); */
    }
}

static void tcConvertBg3s(const struct TcBg3Entry* bg3s, int bg3sCount)
{
    /* for (int i = 0; i < bg3sCount; i++) */
    /* { */
    /*     TC_AUTO(TcTileLayer) bg3Layer = NULL; */
    /*     char* palBmpFilename = NULL; */

    /*     bg3Layer = tcTileLayerNewFromLz77(bg3s[i].bg3Data); */
    /*     tcTileLayerAdd(bg3Layer, 1); */
    /* } */
}

int main()
{
    /* FIXME Check the returned error. */
    mkdir(TILED_DIR, 0755);

    /* FIXME Check the returned error. */
    mkdir(TILESETS_DIR, 0755);

    tcConvertTilesets(sTilesetEntries, TC_LENGTHOF(sTilesetEntries));
    tcConvertBg3s(sBg3Entries, TC_LENGTHOF(sBg3Entries));

    /* FIXME Check the returned error. */
    mkdir(ROOMS_DIR, 0755);

    for (int i = 0; i < getData()->areasCount; i++) {
        tcConvertArea(&getData()->areas[i]);
    }
    return 0;
}
