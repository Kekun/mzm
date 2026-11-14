#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include "tc_io.h"
#include "tc_template.h"

static const char* roomTmjTemplate1 =
    "{ \"compressionlevel\":-1,\n"
    " \"height\":%u,\n"
    " \"infinite\":false,\n"
    " \"layers\":[";

static const char* tmjTileLayerTemplate1 =
    "\n"
    "        {\n"
    "         \"data\":[";

static const char* tmjTileLayerTemplate2 =
    "],\n"
    "         \"height\":%u,\n"
    "         \"id\":%d,\n"
    "         \"name\":\"%s\",\n"
    "         \"opacity\":1,\n"
    "         \"parallaxx\":%lf,\n"
    "         \"parallaxy\":%lf,\n"
    "         \"type\":\"tilelayer\",\n"
    "         \"visible\":%s,\n"
    "         \"width\":%u,\n"
    "         \"x\":0,\n"
    "         \"y\":0\n"
    "        }";

static const char* tmjObjectLayerTemplate1 =
    "\n"
    "        {\n"
    "         \"draworder\":\"topdown\",\n"
    "         \"id\":%d,\n"
    "         \"name\":\"%s\",\n"
    "         \"objects\":[";

static const char* tmjObjectLayerTemplate2 =
    "],\n"
    "         \"opacity\":1,\n"
    "         \"type\":\"objectgroup\",\n"
    "         \"visible\":true,\n"
    "         \"x\":0,\n"
    "         \"y\":0\n"
    "        }\n";

static const char* doorTemplate =
    "\n"
    "                {\n"
    "                 \"height\":%d,\n"
    "                 \"id\":%d,\n"
    "                 \"name\":\"\",\n"
    "                 \"opacity\":1,\n"
    "                 \"properties\":[\n"
    "                        {\n"
    "                         \"name\":\"to\",\n"
    "                         \"type\":\"object\",\n"
    "                         \"value\":%d\n"
    "                        }],\n"
    "                 \"rotation\":0,\n"
    "                 \"type\":\"Door\",\n"
    "                 \"visible\":true,\n"
    "                 \"width\":%d,\n"
    "                 \"x\":%d,\n"
    "                 \"y\":%d\n"
    "                }, \n"
    "                {\n"
    "                 \"height\":0,\n"
    "                 \"id\":%d,\n"
    "                 \"name\":\"\",\n"
    "                 \"opacity\":1,\n"
    "                 \"point\":true,\n"
    "                 \"properties\":[\n"
    "                        {\n"
    "                         \"name\":\"door\",\n"
    "                         \"type\":\"int\",\n"
    "                         \"value\":%d\n"
    "                        }, \n"
    "                        {\n"
    "                         \"name\":\"room\",\n"
    "                         \"type\":\"file\",\n"
    "                         \"value\":\"%s\"\n"
    "                        }],\n"
    "                 \"rotation\":0,\n"
    "                 \"type\":\"DoorDestination\",\n"
    "                 \"visible\":true,\n"
    "                 \"width\":0,\n"
    "                 \"x\":%d,\n"
    "                 \"y\":%d\n"
    "                }";

static const char* objectTemplate =
    "\n"
    "                {\n"
    "                 \"height\":0,\n"
    "                 \"id\":%d,\n"
    "                 \"name\":\"\",\n"
    "                 \"opacity\":1,\n"
    "                 \"point\":true,\n"
    "                 \"properties\":[\n"
    "                        {\n"
    "                         \"name\":\"kind\",\n"
    "                         \"type\":\"int\",\n"
    "                         \"value\":%d\n"
    "                        }],\n"
    "                 \"rotation\":0,\n"
    "                 \"type\":\"\",\n"
    "                 \"visible\":true,\n"
    "                 \"width\":0,\n"
    "                 \"x\":%d,\n"
    "                 \"y\":%d\n"
    "                }";

static const char* tmjImageLayerTemplate =
    "\n"
    "        {\n"
    "         \"id\":%u,\n"
    "         \"image\":\"%s\",\n"
    "         \"imageheight\":%u,\n"
    "         \"imagewidth\":%u,\n"
    "         \"name\":\"%s\",\n"
    "         \"opacity\":1,\n"
    "         \"parallaxx\":%lf,\n"
    "         \"parallaxy\":%lf,\n"
    "         \"repeatx\":true,\n"
    "         \"repeaty\":true,\n"
    "         \"type\":\"imagelayer\",\n"
    "         \"visible\":true,\n"
    "         \"x\":0,\n"
    "         \"y\":0\n"
    "        }";

static const char* roomTmjTemplate2 =
    "],\n"
    " \"nextlayerid\":%d,\n"
    " \"nextobjectid\":%d,\n"
    " \"orientation\":\"orthogonal\",\n"
    " \"properties\":[";

static const char* tmjPropertyTemplate =
    "\n"
    "        {\n"
    "         \"name\":\"%s\",\n"
    "         \"type\":\"%s\",\n"
    "         \"value\":%s\n"
    "        }";

static const char* roomTmjTemplate3 =
    "],\n"
    " \"renderorder\":\"right-down\",\n"
    " \"tiledversion\":\"1.12.2\",\n"
    " \"tileheight\":%u,\n"
    " \"tilesets\":[";

static const char* tmjTileset =
    "\n"
    "        {\n"
    "         \"firstgid\":%d,\n"
    "         \"source\":\"%s\"\n"
    "        }";

static const char* tmjEmbeddedTileset =
    "\n"
    "        {\n"
    "         \"columns\":16,\n"
    "         \"firstgid\":%u,\n"
    "         \"image\":\"%s\",\n"
    "         \"imageheight\":528,\n"
    "         \"imagewidth\":256,\n"
    "         \"margin\":0,\n"
    "         \"name\":\"tileset_8\",\n"
    "         \"spacing\":0,\n"
    "         \"tilecount\":528,\n"
    "         \"tileheight\":16,\n"
    "         \"tilewidth\":16\n"
    "        }";

static const char* roomTmjTemplate4 =
    "],\n"
    " \"tilewidth\":%u,\n"
    " \"type\":\"map\",\n"
    " \"version\":\"1.10\",\n"
    " \"width\":%u\n"
    "}";

static const char* tsjTemplate =
    "{ \"columns\":%u,\n"
    " \"image\":\"%s\",\n"
    " \"imageheight\":%d,\n"
    " \"imagewidth\":%d,\n"
    " \"margin\":0,\n"
    " \"name\":\"%s\",\n"
    " \"spacing\":0,\n"
    " \"tilecount\":%d,\n"
    " \"tiledversion\":\"1.12.2\",\n"
    " \"tileheight\":%u,\n"
    " \"tilewidth\":%u,\n"
    " \"type\":\"tileset\",\n"
    " \"version\":\"1.10\"\n"
    "}";

static void printComma(FILE* file, bool* needsComma)
{
    if (*needsComma)
        fprintf(file, ", ");
    else
        *needsComma = true;
}

static void fprintTmjTileLayerData(FILE* file, unsigned int width, unsigned int height, const int* data)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (x == width - 1 && y == height - 1)
            {
                fprintf(file, "%u", data[x + y * width]);
            }
            else if (x == width - 1)
            {
                fprintf(file, "%u,\n            ", data[x + y * width]);
            }
            else
            {
                fprintf(file, "%u, ", data[x + y * width]);
            }
        }
    }
}

static void fprintTmjTileLayer(FILE* file, const TcTileLayer* tileLayer, int layerId, const char* name, bool visible, double paralaxX, double paralaxY, bool* prependComma)
{
    printComma(file, prependComma);
    fprintf(file, tmjTileLayerTemplate1);
    fprintTmjTileLayerData(file, tileLayer->width, tileLayer->height, tileLayer->data);
    fprintf(file, tmjTileLayerTemplate2, tileLayer->height, layerId, name, paralaxX, paralaxY, visible ? "true" : "false", tileLayer->width);
}

static void fprintRoomDoorsLayer(FILE* file, const TcDoor* doors, int doorsCount, int layerId, int* objectId, bool* prependComma)
{
    printComma(file, prependComma);
    fprintf(file, tmjObjectLayerTemplate1, layerId, "doors");
    for (int i = 0; i < doorsCount; i++)
    {
        int doorId = *objectId;
        int destinationId = *objectId + 1;
        int height = (doors[i].bounds[TC_BOUND_BOTTOM] - doors[i].bounds[TC_BOUND_TOP] + 1) * 16;
        int width = (doors[i].bounds[TC_BOUND_RIGHT] - doors[i].bounds[TC_BOUND_LEFT] + 1) * 16;
        int doorX = doors[i].bounds[TC_BOUND_LEFT] * 16;
        int doorY = doors[i].bounds[TC_BOUND_TOP] * 16;
        /* FIXME I mixed the destination's location and the exit offset, they aren't the same. */
        int destinationX = doorX + width / 2 + doors[i].exit[TC_COORD_X];
        int destinationY = doorY + height / 2 + doors[i].exit[TC_COORD_Y];
        /* FIXME Maybe use names instead? */
        int toDoor = 0;
        /* FIXME Get the real value. */
        const char* toRoom = "brinstar_1.tmj";
        if (i != 0) fprintf(file, ",");
        fprintf(file, doorTemplate, height, doorId, destinationId, width, doorX, doorY, destinationId, toDoor, toRoom, destinationX, destinationY);
        *objectId += 2;
    }
    fprintf(file, tmjObjectLayerTemplate2);
}

static void fprintRoomObjectsLayer(FILE* file, const TcObject* objects, int objectsCount, int layerId, const char* name, int* objectId, bool* prependComma)
{
    printComma(file, prependComma);
    fprintf(file, tmjObjectLayerTemplate1, layerId, name);
    for (int i = 0; i < objectsCount; i++)
    {
        if (i != 0) fprintf(file, ",");
        fprintf(file, objectTemplate, *objectId, objects[i].kind, objects[i].x, objects[i].y);
        *objectId += 1;
    }
    fprintf(file, tmjObjectLayerTemplate2);
}

static void fprintTmjImageLayer(FILE* file, int layerId, const char* name, const char* imageRelPath, int width, int height, double paralaxX, double paralaxY, bool* prependComma)
{
    printComma(file, prependComma);
    fprintf(file, tmjImageLayerTemplate, layerId, imageRelPath, height, width, name, paralaxX, paralaxY);
}

static void fprintTmjTileset(FILE* file, const struct TcTileset* tileset, bool* prependComma)
{
    printComma(file, prependComma);
    fprintf(file, tmjTileset, tileset->firstgid, tileset->source);
}

static void fprintIntProperty(FILE* file, const char* name, int value, bool* prependComma)
{
    char* valueStr = NULL;

    printComma(file, prependComma);
    asprintf(&valueStr, "%d", value);
    fprintf(file, tmjPropertyTemplate, name, "int", valueStr);

    free(valueStr);
}

static void fprintStringProperty(FILE* file, const char* name, const char* value, bool* prependComma)
{
    char* valueStr = NULL;

    assert(value != NULL);
    printComma(file, prependComma);
    asprintf(&valueStr, "\"%s\"", value);
    fprintf(file, tmjPropertyTemplate, name, "string", valueStr);

    free(valueStr);
}

static void fprintRoomTmj(FILE* file,
                          const TcRoom* room,
                          const struct TcTileset* tilesets,
                          int tilesetsCount)
{
    const int tileHeight = 16;
    const int tileWidth = 16;
    int layerId = 1;
    int objectId = 1;

    fprintf(file, roomTmjTemplate1, room->clipDataLayer->height);

    {
        bool prependComma = false;

        /* FIXME bg3 isn't optional but it's not handled yet as it's LZ77. */
        if (room->bg3Layer) fprintTmjImageLayer(file, layerId++, "bg3", "", room->bg3Layer->width, room->bg3Layer->height, room->bg3ScrollingX, room->bg3ScrollingY, &prependComma);

        if (room->bg0Layer && room->bg0Priority == 3) fprintTmjTileLayer(file, room->bg0Layer, layerId++, "bg0", true, 1.0, 1.0, &prependComma);

        if (room->bg2Layer) fprintTmjTileLayer(file, room->bg2Layer, layerId++, "bg2", true, 1.0, 1.0, &prependComma);

        if (room->bg0Layer && room->bg0Priority == 2) fprintTmjTileLayer(file, room->bg0Layer, layerId++, "bg0", true, 1.0, 1.0, &prependComma);

        /* Samus is drawn here. */

        if (room->bg0Layer && room->bg0Priority == 1) fprintTmjTileLayer(file, room->bg0Layer, layerId++, "bg0", true, 1.0, 1.0, &prependComma);

        fprintTmjTileLayer(file, room->bg1Layer, layerId++, "bg1", true, 1.0, 1.0, &prependComma);

        if (room->bg0Layer && room->bg0Priority == 0) fprintTmjTileLayer(file, room->bg0Layer, layerId++, "bg0", true, 1.0, 1.0, &prependComma);

        fprintTmjTileLayer(file, room->clipDataLayer, layerId++, "clipdata", false, 1.0, 1.0, &prependComma);

        fprintRoomDoorsLayer(file, room->doors, room->doorsCount, layerId++, &objectId, &prependComma);

        fprintRoomObjectsLayer(file, room->defaultObjects, room->defaultObjectsCount, layerId++, "objects_default", &objectId, &prependComma);

        if (room->firstObjects) fprintRoomObjectsLayer(file, room->firstObjects, room->firstObjectsCount, layerId++, "objects_first_event", &objectId, &prependComma);

        if (room->secondObjects) fprintRoomObjectsLayer(file, room->secondObjects, room->secondObjectsCount, layerId++, "objects_second_event", &objectId, &prependComma);
    }

    fprintf(file, roomTmjTemplate2, layerId, objectId);

    {
        bool prependComma = false;

        /* u8 tileset; */
        /* BgProperty bg0Prop; */
        /* BgProperty bg1Prop; */
        /* BgProperty bg2Prop; */
        /* BgProperty bg3Prop; */
        /* const u8* pBg0Data; */
        /* const u8* pBg1Data; */
        /* const u8* pBg2Data; */
        /* const u8* pClipData; */
        /* const u8* pBg3Data; */

        /* const struct SpriteSpawn* pDefaultSpriteLayer; */
        /* u8 defaultSpriteset; */

        /* u8 firstSpriteLayerEvent; */
        /* const struct SpriteSpawn* pFirstSpriteLayer; */
        /* u8 firstSpriteset; */

        /* u8 secondSpriteLayerEvent; */
        /* const struct SpriteSpawn* pSecondSpriteLayer; */
        /* u8 secondSpriteset; */

        if (room->transparency) fprintStringProperty (file, "transparency", room->transparency, &prependComma);
        if (room->effect) fprintStringProperty (file, "effect", room->effect, &prependComma);
        if (room->effect) fprintIntProperty (file, "effectY", room->effectY, &prependComma);
        fprintStringProperty (file, "music", room->music, &prependComma);
    }

    fprintf(file, roomTmjTemplate3, tileHeight);

    {
        bool prependComma = false;

        for (int i = 0; i < tilesetsCount; i++)
            fprintTmjTileset(file, &tilesets[i], &prependComma);
    }

    fprintf(file, roomTmjTemplate4, tileWidth, room->clipDataLayer->width);
}

void tcWriteRoomTmj(const char* tmjPath,
                    const TcRoom* room,
                    const struct TcTileset* tilesets,
                    int tilesetsCount)
{
    TC_AUTO(FILE) file = NULL;

    file = fopen(tmjPath, "w");
    if (file == NULL) {
        perror("open failed");
        return;
    }

    fprintRoomTmj(file, room, tilesets, tilesetsCount);
}

/* void tcWriteBg3Tmj(const char* tmjPath, */
/*                    const TcTileLayer* bg3Layer, */
/*                    const struct TcTileset* tilesets, */
/*                    int tilesetsCount) */
/* { */
/*     TC_AUTO(FILE) file = NULL; */

/*     file = fopen(tmjPath, "w"); */
/*     if (file == NULL) { */
/*         perror("open failed"); */
/*         return; */
/*     } */

/*     fprintBg3Tmj(file, clipDataLayer, bg0Layer, bg1Layer, bg2Layer, bg3Layer, tilesets, tilesetsCount); */
/* } */

static void fprintPalettes(FILE* file,
                           const char* const* palettes,
                           int palettesCount)
{
    static const char* blocksetTemplate1 =
        "[\n"
        "  [\n";

    static const char* blocksetTemplate2 =
        "\n"
        "  ]\n"
        "]";

    fprintf(file, blocksetTemplate1);

    for (int palette = 0; palette < palettesCount; palette++) {
        if (palette != 0) fprintf(file, "\n  ],\n  [\n");
        for (int color = 0; color < 16; color++) {
            if (color != 0) fprintf(file, ",\n");
            fprintf(file, "    \"%s\"", palettes[palette * 16 + color]);
        }
    }

    fprintf(file, blocksetTemplate2);
}

void tcWritePalettes(const char* mzmpalPath,
                     const char* const* palettes,
                     int palettesCount)
{
    TC_AUTO(FILE) file = NULL;

    file = fopen(mzmpalPath, "w");
    if (file == NULL) {
        perror("open failed");
        return;
    }

    fprintPalettes(file, palettes, palettesCount);
}

static void fprintBlockset(FILE* file,
                           const TcTileLayer* tilemapLayer,
                           const struct TcTileset* tilesets,
                           int tilesetsCount,
                           const char* const* palettes,
                           int rows)
{
    static const char* blocksetTemplate1 =
        "{\n"
        "  \"palettes\": [\n"
        "    [\n";

    static const char* blocksetTemplate2 =
        "\n"
        "    ]\n"
        "  ],\n"
        "  \"rows\": %u,\n"
        "  \"tiles\": [\n";

    static const char* blocksetTemplate3 =
        "\n"
        "  ],\n"
        "  \"tileset\": \"%s\"\n"
        "}";

    fprintf(file, blocksetTemplate1);

    /* Tilemaps have 14 palettes. */
    for (int palette = 0; palette < 14; palette++) {
        if (palette != 0) fprintf(file, "\n    ],\n    [\n");
        for (int color = 0; color < 16; color++) {
            if (color != 0) fprintf(file, ",\n");
            fprintf(file, "      \"%s\"", palettes[palette * 16 + color]);
        }
    }

    fprintf(file, blocksetTemplate2, rows);

    for (int cell = 0; cell < tilemapLayer->width * tilemapLayer->height; cell++) {
        if (cell != 0) fprintf(file, ",\n");
        fprintf(file, "    %u", tilemapLayer->data[cell]);
    }

    fprintf(file, blocksetTemplate3, tilesets[0].source);
}

void tcWriteBlockset(const char* tmjPath,
                     const TcTileLayer* tilemapLayer,
                     const struct TcTileset* tilesets,
                     int tilesetsCount,
                     const char* const* palettes,
                     int rows)
{
    TC_AUTO(FILE) file = NULL;

    file = fopen(tmjPath, "w");
    if (file == NULL) {
        perror("open failed");
        return;
    }

    fprintBlockset(file, tilemapLayer, tilesets, tilesetsCount, palettes, rows);
}

static void fprintTilemapTsj(FILE* file,
                             const char* imageFilename,
                             const char* tilesetName,
                             int rows)
{
    const int tileSize = 16;
    const int columns = 16;
    const int tilesCount = columns * rows;
    int imageWidth = columns * tileSize;
    int imageHeight = rows * tileSize;
    fprintf(file, tsjTemplate, columns, imageFilename, imageHeight, imageWidth, tilesetName, columns * rows, tileSize, tileSize);
}

void tcWriteTilemapTsj(const char* tsjPath,
                       const char* imageFilename,
                       const char* tilesetName,
                       int rows)
{
    TC_AUTO(FILE) file = NULL;

    file = fopen(tsjPath, "w");
    if (file == NULL) {
        perror("open failed");
        return;
    }

    fprintTilemapTsj(file, imageFilename, tilesetName, rows);
}
