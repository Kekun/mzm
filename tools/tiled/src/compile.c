#include <assert.h>
#include <stdint.h>
#include "json.h"
#include "tiled_compression.h"
#include "tiled_io.h"
#include "tiled_string.h"

typedef struct json_value TiledJsonValue;
TILED_AUTO_DEFINE(TiledJsonValue, json_free)

/* FIXME First deduplicate the background tiles, then deduplicate the
 * backgrounds. */

bool tiledForeachBackgroundCb(const char* parentPath, const char* childName, void* userData)
{
    TILED_AUTOFREE char* backgroundName = tiledStripSuffix(childName, ".mbg");
    TILED_AUTOFREE char* backgroundPath = tiledJoinPath(parentPath, childName);
    TILED_AUTOFREE char* backgroundContent = tiledFileReadAll(backgroundPath);
    TILED_AUTO(TiledJsonValue) backgroundJson = json_decode(backgroundContent);
    TiledJsonValue* widthJsonValue;
    TiledJsonValue* heightJsonValue;
    TiledJsonValue* tilesJsonValue;
    int width;
    int height;
    int tilesCount;
    TILED_AUTOFREE uint16_t* tiles;
    int tilesSize;
    int backgroundCompressedCapacity;
    int backgroundCompressedLength;
    TILED_AUTOFREE uint8_t* backgroundCompressed;
    const int sizeInfoHeaderSize = 4;

    widthJsonValue = json_object_get(backgroundJson, "width");
    if (!json_is_number(widthJsonValue))
        return false;

    width = (int)json_number_get(widthJsonValue);

    heightJsonValue = json_object_get(backgroundJson, "height");
    if (!json_is_number(heightJsonValue))
        return false;

    height = (int)json_number_get(heightJsonValue);

    if ((width != 32 && width != 64) || (height != 32 && height != 64))
        return false;

    tilesJsonValue = json_object_get(backgroundJson, "tiles");
    if (!json_is_array(tilesJsonValue))
        return false;

    tilesCount = json_array_count(tilesJsonValue);
    if (tilesCount != width * height)
        return false;

    tiles = calloc(tilesCount, sizeof(tiles[0]));
    for (int i = 0; i < tilesCount; i++)
    {
        TiledJsonValue* tileJsonValue;

        tileJsonValue = json_array_get(tilesJsonValue, i);
        if (!json_is_number(tileJsonValue))
            return false;

        /* FIXME Write it in little endian. */
        tiles[i] = (uint16_t)(int)json_number_get(tileJsonValue);
    }

    tilesSize = tilesCount * sizeof(tiles[0]);
    /* Ideally we should use a collection with a growing capacity, but let's not
     * bother for now and simply reserve more than should be needed. */
    backgroundCompressedCapacity = tilesSize * 2;
    backgroundCompressed = malloc(sizeInfoHeaderSize + backgroundCompressedCapacity);

    /* Write the size info header, 32 bits little endian. */
    backgroundCompressed[0] = (height == 64 ? 2 : 0) | (width == 64 ? 1 : 0);
    backgroundCompressed[1] = 0;
    backgroundCompressed[2] = 0;
    backgroundCompressed[3] = 0;

    backgroundCompressedLength = tiledCompLZ77((const uint8_t*)tiles, tilesSize, &backgroundCompressed[sizeInfoHeaderSize]);
    if (backgroundCompressedLength > backgroundCompressedCapacity)
        return false;

    /* FIXME Write the background in C files, E.g. src/generated/backgrounds.c
     * and include/generated/backgrounds.h. */

    printf("background %s: %dx%d size %d compressed %d\n", backgroundName, width, height, tilesSize, backgroundCompressedLength);

    printf("const u8 sBackground_%s[%d] = {\n    ", backgroundName, backgroundCompressedLength);
    for (int i = 0; i < sizeInfoHeaderSize + backgroundCompressedLength; i++)
        printf(i == 0 ? "0x%02xu" : i % 16 == 0 ? ",\n    0x%02xu" : ",0x%02xu", backgroundCompressed[i]);
    printf("\n};\n");

    return true;
}

bool tiledForeachRoomCb(const char* parentPath, const char* childName, void* userData)
{
    const char* areaName = (const char*)userData;
    TILED_AUTOFREE char* roomName = tiledStripSuffix(childName, ".tmj");

    printf("area: %s, room: %s\n", areaName, roomName);

    return true;
}

bool tiledForeachAreaCb(const char* parentPath, const char* childName, void* userData)
{
    TILED_AUTOFREE char* areaName = tiledStripSuffix(childName, ".world");
    TILED_AUTOFREE char* areaPath = tiledJoinPath(parentPath, areaName);

    tiledDirForeach(areaPath, ".tmj", tiledForeachRoomCb, areaName);

    return true;
}

bool tiledForeachTilesetCb(const char* parentPath, const char* childName, void* userData)
{
    TILED_AUTOFREE char* tilesetName = tiledStripSuffix(childName, ".mts");

    printf("tileset: %s\n", tilesetName);

    return true;
}

int main(void)
{
    tiledDirForeach(BACKGROUNDS_DIR, ".mbg", tiledForeachBackgroundCb, NULL);

    tiledDirForeach(ROOMS_DIR, ".world", tiledForeachAreaCb, NULL);

    tiledDirForeach(TILESETS_DIR, ".mts", tiledForeachTilesetCb, NULL);

    return 0;
}
