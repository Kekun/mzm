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
    int kind;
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
    TcTileLayer* bg3Layer;
    float bg3ScrollingX;
    float bg3ScrollingY;
    const char* transparency;
    int bg0Priority;
    TcObject* defaultObjects;
    int defaultObjectsCount;
    TcObject* firstObjects;
    int firstObjectsCount;
    TcObject* secondObjects;
    int secondObjectsCount;
    // uint8_t defaultSpriteset;
    // uint8_t firstSpriteLayerEvent;
    // uint8_t firstSpriteset;
    // uint8_t secondSpriteLayerEvent;
    // uint8_t secondSpriteset;
    const char* effect;
    int effectY;
    const char* music;
    // FIXME Have a custom type for the scrolls.
    const TcScroll* scrolls;
    int scrollsCount;
    TcDoor* doors;
    int doorsCount;
} TcRoom;

typedef struct {
    int id;
    char* name;
    TcRoom* rooms;
    int roomsCount;
} TcArea;

typedef struct {
    TcArea* areas;
    int areasCount;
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

const TcData* getData(void);

#endif /* TC_DATA_H */
