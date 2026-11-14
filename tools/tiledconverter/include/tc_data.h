#ifndef TC_DATA_H
#define TC_DATA_H

#include <stdint.h>
#include "tc_tile_layer.h"

#include "structs/connection.h"
#include "structs/room.h"

typedef uint8_t TcCoord;
enum {
    TC_COORD_X,
    TC_COORD_Y,
    TC_COORD_COUNT,
};

typedef uint8_t TcBound;
enum {
    TC_BOUND_LEFT,
    TC_BOUND_RIGHT,
    TC_BOUND_TOP,
    TC_BOUND_BOTTOM,
    TC_BOUND_COUNT,
};

typedef uint8_t TcPaletteAnimationKind;
enum {
    TC_PALETTE_ANIMATION_KIND_NONE,
    TC_PALETTE_ANIMATION_KIND_NORMAL,
    TC_PALETTE_ANIMATION_KIND_ALTERNATE,
    TC_PALETTE_ANIMATION_KIND_REVERSE,
};

typedef uint8_t TcTileAnimationKind;
enum {
    TC_TILE_ANIMATION_KIND_NONE,
    TC_TILE_ANIMATION_KIND_NORMAL,

    TC_TILE_ANIMATION_KIND_NORMAL_ONCE = 3,
    TC_TILE_ANIMATION_KIND_ALTERNATE,
    TC_TILE_ANIMATION_KIND_REVERSE_ONCE,
    TC_TILE_ANIMATION_KIND_REVERSE
};

typedef struct {
    uint8_t left;
    uint8_t right;
    uint8_t top;
    uint8_t bottom;
    uint8_t blockX;
    uint8_t blockY;
    TcBound bound;
    uint8_t value;
} TcScroll;

typedef struct {
    int id;
    // FIXME Extract relevant information from the door type.
    DoorType type;
    uint8_t bounds[TC_BOUND_COUNT];
    int toRoom;
    int toDoor;
    int8_t exit[TC_COORD_COUNT];
} TcDoor;

typedef struct {
    char* kind;
    int x;
    int y;
} TcObject;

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
    TcTileLayer* clipDataLayer;
    TcTileLayer* bg0Layer;
    TcTileLayer* bg1Layer;
    TcTileLayer* bg2Layer;
    int bg3;
    float bg3ScrollingX;
    float bg3ScrollingY;
    float bg0Opacity;
    bool bg0BlendAdd;
    int bg0Priority;
    int defaultObjectsCount;
    TcObject* defaultObjects;
    int firstObjectsCount;
    TcObject* firstObjects;
    int secondObjectsCount;
    TcObject* secondObjects;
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
    const TcScroll* scrolls;
    int doorsCount;
    TcDoor* doors;
} TcRoom;

typedef struct {
    int id;
    char* name;
    int roomsCount;
    TcRoom* rooms;
} TcArea;

typedef struct {
    int id;
    char* name;
    TcTileLayer* tileLayer;
    uint8_t tilesetId;
} TcBackground;

typedef struct {
    int id;
    TcPaletteAnimationKind kind;
    double durationSeconds;
    uint8_t statesCount;
    // FIXME Drop?
    // uint8_t framesPerState;
    const uint16_t* palettePerState;
} TcAnimatedPalette;

typedef struct {
    int id;
    TcTileAnimationKind kind;
    double durationSeconds;
    uint8_t statesCount;
    // FIXME Drop?
    // uint8_t framesPerState;
    const uint8_t* graphicsPerState;
} TcAnimatedGraphics;

typedef struct {
    int id;
    uint8_t animatedGraphicsIds[16];
} TcAnimatedTileset;

typedef struct {
    int areasCount;
    TcArea* areas;
    int backgroundsCount;
    TcBackground* backgrounds;
    int animatedPalettesCount;
    TcAnimatedPalette* animatedPalettes;
    int animatedGraphicsCount;
    TcAnimatedGraphics* animatedGraphics;
    int animatedTilesetsCount;
    TcAnimatedTileset* animatedTilesets;
} TcData;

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

const TcData* tcGetData(void);

#endif /* TC_DATA_H */
