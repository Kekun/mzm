#ifndef TILED_DATA_H
#define TILED_DATA_H

#include <stdint.h>
#include "tiled_tile_layer.h"

typedef uint8_t TiledCoord;
enum {
    TILED_COORD_X,
    TILED_COORD_Y,
    TILED_COORD_COUNT,
};

typedef uint8_t TiledBound;
enum {
    TILED_BOUND_LEFT,
    TILED_BOUND_RIGHT,
    TILED_BOUND_TOP,
    TILED_BOUND_BOTTOM,
    TILED_BOUND_COUNT,
};

typedef uint8_t TiledPaletteAnimationKind;
enum {
    TILED_PALETTE_ANIMATION_KIND_NONE,
    TILED_PALETTE_ANIMATION_KIND_NORMAL,
    TILED_PALETTE_ANIMATION_KIND_ALTERNATE,
    TILED_PALETTE_ANIMATION_KIND_REVERSE,
};

typedef uint8_t TiledTileAnimationKind;
enum {
    TILED_TILE_ANIMATION_KIND_NONE,
    TILED_TILE_ANIMATION_KIND_NORMAL,

    TILED_TILE_ANIMATION_KIND_NORMAL_ONCE = 3,
    TILED_TILE_ANIMATION_KIND_ALTERNATE,
    TILED_TILE_ANIMATION_KIND_REVERSE_ONCE,
    TILED_TILE_ANIMATION_KIND_REVERSE
};

typedef struct {
    uint8_t left;
    uint8_t right;
    uint8_t top;
    uint8_t bottom;
    uint8_t blockX;
    uint8_t blockY;
    TiledBound bound;
    uint8_t value;
} TiledScroll;

typedef union {
    struct {
        bool isCustom;
        const char* kind;
        int exitX;
        int exitY;
    } asCustom;
    struct {
        bool isCustom;
        const char* className;
        const char* hatchName;
        const char* directionClassName;
        const char* directionName;
    } asClass;
} TiledConnectionInfo;

typedef struct {
    int id;
    char* name;
    // FIXME Extract relevant information from the door type.
    uint8_t bounds[TILED_BOUND_COUNT];
    int toArea;
    int toRoom;
    int toConnection;
    bool hasEvent;
    char* toRoomRelPath;
    char* toConnectionName;
    int8_t exit[TILED_COORD_COUNT];
    TiledConnectionInfo info;
} TiledConnection;

typedef struct {
    char* kind;
    int x;
    int y;
} TiledObject;

typedef struct {
    int id;
    int areaId;
    uint8_t mapX;
    uint8_t mapY;
    uint8_t tilesetId;
    // BgProperty bg0Prop;
    // BgProperty bg1Prop;
    // BgProperty bg2Prop;
    // BgProperty bg3Prop;
    TiledTileLayer* clipDataLayer;
    TiledTileLayer* bg0Layer;
    TiledTileLayer* bg1Layer;
    TiledTileLayer* bg2Layer;
    int bg3;
    float bg3ScrollingX;
    float bg3ScrollingY;
    float bg0Opacity;
    bool bg0BlendAdd;
    int bg0Priority;
    int defaultObjectsCount;
    TiledObject* defaultObjects;
    int firstObjectsCount;
    TiledObject* firstObjects;
    int secondObjectsCount;
    TiledObject* secondObjects;
    // uint8_t defaultSpriteset;
    // uint8_t firstSpriteLayerEvent;
    // uint8_t firstSpriteset;
    // uint8_t secondSpriteLayerEvent;
    // uint8_t secondSpriteset;
    const char* effect;
    int effectY;
    const char* music;
    // FIXME Have a custom type for the scrolls.
    int scrollsCount;
    const TiledScroll* scrolls;
    int connectionsCount;
    TiledConnection* connections;
} TiledRoom;

typedef struct {
    int id;
    char* name;
    int roomsCount;
    TiledRoom* rooms;
    int* doorIdInRoom;
    int* roomDoorsCount;
} TiledArea;

typedef struct {
    int id;
    char* name;
    TiledTileLayer* tileLayer;
    uint8_t tilesetId;
} TiledBackground;

typedef struct {
    int id;
    TiledPaletteAnimationKind kind;
    double durationSeconds;
    uint8_t statesCount;
    // FIXME Drop?
    // uint8_t framesPerState;
    const uint16_t* palettePerState;
} TiledAnimatedPalette;

typedef struct {
    int id;
    TiledTileAnimationKind kind;
    double durationSeconds;
    uint8_t statesCount;
    // FIXME Drop?
    // uint8_t framesPerState;
    const uint8_t* graphicsPerState;
} TiledAnimatedGraphics;

typedef struct {
    int id;
    uint8_t animatedGraphicsIds[16];
} TiledAnimatedTileset;

typedef struct {
    int areasCount;
    TiledArea* areas;
    int backgroundsCount;
    TiledBackground* backgrounds;
    int animatedPalettesCount;
    TiledAnimatedPalette* animatedPalettes;
    int animatedGraphicsCount;
    TiledAnimatedGraphics* animatedGraphics;
    int animatedTilesetsCount;
    TiledAnimatedTileset* animatedTilesets;
} TiledData;

/* Extracted from MAGE. */
static const int tilemapHeight[79] = {
    11,
    27,
    27,
    27,
    19,
    20,
    37,
    27,
    33,
    21,
    0x2f,
    0x21,
    0x17,
    0x21,
    0x1b,
    0x1b,
    0x2a,
    0x21,
    0x13,
    0x1a,
    0x13,
    0x21,
    0x18,
    0x1f,
    0x1e,
    0x1a,
    0x26,
    0xe,
    0x23,
    0x14,
    0x30,
    0x1b,
    0x1b,
    0x12,
    0x21,
    0x23,
    0x1c,
    0x21,
    0x2d,
    0x1b,
    0x1f,
    0x1f,
    0xe,
    0x23,
    0x2d,
    0x2d,
    0x1b,
    0x1b,
    0x2d,
    0x2d,
    0x3c,
    0x14,
    0x2f,
    0x21,
    0x1a,
    0x21,
    0x26,
    0x2f,
    0x2f,
    0x2f,
    0x2f,
    0x25,
    0x1b,
    0x1b,
    0x24,
    0x16,
    0x13,
    0x21,
    0x1c,
    0x1a,
    0x2d,
    0x3c,
    0x12,
    0x1b,
    0x2f,
    0x13,
    0xd,
    0x11,
    0xe,
};

const TiledData* tiledGetData(void);

#endif /* TILED_DATA_H */
