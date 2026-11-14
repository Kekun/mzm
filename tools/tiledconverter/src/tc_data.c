#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "tc_data.h"
#include "tc_enum_nick.h"
#include "tc_macros.h"

#include "constants/connection.h"
#include "data/clipdata_data.h"
#include "data/default_background_data.h"
#include "data/rooms/brinstar_rooms_data.h"
#include "data/rooms/chozodia_rooms_data.h"
#include "data/rooms/crateria_rooms_data.h"
#include "data/rooms/kraid_rooms_data.h"
#include "data/rooms/norfair_rooms_data.h"
#include "data/rooms/ridley_rooms_data.h"
#include "data/rooms/tourian_rooms_data.h"
#include "data/rooms_data.h"

/* Copied from src/scroll.c */
static const u8* sScrollPointer_Empty[] = {
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8* sBrinstarScrolls[] = {
    sBrinstar_0_Scrolls,
    sBrinstar_1_Scrolls,
    sBrinstar_2_Scrolls,
    sBrinstar_3_Scrolls,
    sBrinstar_4_Scrolls,
    sBrinstar_5_Scrolls,
    sBrinstar_6_Scrolls,
    sBrinstar_7_Scrolls,
    sBrinstar_8_Scrolls,
    sBrinstar_9_Scrolls,
    sBrinstar_10_Scrolls,
    sBrinstar_11_Scrolls,
    sBrinstar_12_Scrolls,
    sBrinstar_13_Scrolls,
    sBrinstar_14_Scrolls,
    sBrinstar_15_Scrolls,
    sBrinstar_16_Scrolls,
    sBrinstar_17_Scrolls,
    sBrinstar_18_Scrolls,
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8* sKraidScrolls[] = {
    sKraid_0_Scrolls,
    sKraid_1_Scrolls,
    sKraid_2_Scrolls,
    sKraid_3_Scrolls,
    sKraid_4_Scrolls,
    sKraid_5_Scrolls,
    sKraid_6_Scrolls,
    sKraid_7_Scrolls,
    sKraid_8_Scrolls,
    sKraid_9_Scrolls,
    sKraid_10_Scrolls,
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8* sNorfairScrolls[] = {
    sNorfair_0_Scrolls,
    sNorfair_1_Scrolls,
    sNorfair_2_Scrolls,
    sNorfair_3_Scrolls,
    sNorfair_4_Scrolls,
    sNorfair_5_Scrolls,
    sNorfair_6_Scrolls,
    sNorfair_7_Scrolls,
    sNorfair_8_Scrolls,
    sNorfair_9_Scrolls,
    sNorfair_10_Scrolls,
    sNorfair_11_Scrolls,
    sNorfair_12_Scrolls,
    sNorfair_13_Scrolls,
    sNorfair_14_Scrolls,
    sNorfair_15_Scrolls,
    sNorfair_16_Scrolls,
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8* sRidleyScrolls[] = {
    sRidley_0_Scrolls,
    sRidley_1_Scrolls,
    sRidley_2_Scrolls,
    sRidley_3_Scrolls,
    sRidley_4_Scrolls,
    sRidley_5_Scrolls,
    sRidley_6_Scrolls,
    sRidley_7_Scrolls,
    sRidley_8_Scrolls,
    sRidley_9_Scrolls,
    sRidley_10_Scrolls,
    sRidley_11_Scrolls,
    sRidley_12_Scrolls,
    sRidley_13_Scrolls,
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8* sTourianScrolls[] = {
    sTourian_0_Scrolls,
    sTourian_1_Scrolls,
    sTourian_2_Scrolls,
    sTourian_3_Scrolls,
    sTourian_4_Scrolls,
    sTourian_5_Scrolls,
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8* sCrateriaScrolls[] = {
    sCrateria_0_Scrolls,
    sCrateria_1_Scrolls,
    sCrateria_2_Scrolls,
    sCrateria_3_Scrolls,
    sCrateria_4_Scrolls,
    sCrateria_5_Scrolls,
    sCrateria_6_Scrolls,
    sCrateria_7_Scrolls,
    sCrateria_8_Scrolls,
    sCrateria_9_Scrolls,
    sCrateria_10_Scrolls,
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8* sChozodiaScrolls[] = {
    sChozodia_0_Scrolls,
    sChozodia_1_Scrolls,
    sChozodia_2_Scrolls,
    sChozodia_3_Scrolls,
    sChozodia_4_Scrolls,
    sChozodia_5_Scrolls,
    sChozodia_6_Scrolls,
    sChozodia_7_Scrolls,
    sChozodia_8_Scrolls,
    sChozodia_9_Scrolls,
    sChozodia_10_Scrolls,
    sChozodia_11_Scrolls,
    sChozodia_12_Scrolls,
    sChozodia_13_Scrolls,
    sChozodia_14_Scrolls,
    sChozodia_15_Scrolls,
    sChozodia_16_Scrolls,
    sChozodia_17_Scrolls,
    sChozodia_18_Scrolls,
    sChozodia_19_Scrolls,
    sChozodia_20_Scrolls,
    sChozodia_21_Scrolls,
    sChozodia_22_Scrolls,
    sChozodia_23_Scrolls,
    sChozodia_24_Scrolls,
    sChozodia_25_Scrolls,
    sChozodia_26_Scrolls,
    sChozodia_27_Scrolls,
    sChozodia_28_Scrolls,
    sChozodia_29_Scrolls,
    sChozodia_30_Scrolls,
    sChozodia_31_Scrolls,
    sChozodia_32_Scrolls,
    sChozodia_33_Scrolls,
    sChozodia_34_Scrolls,
    sChozodia_35_Scrolls,
    sChozodia_36_Scrolls,
    sChozodia_37_Scrolls,
    sChozodia_38_Scrolls,
    sChozodia_39_Scrolls,
    sChozodia_40_Scrolls,
    sChozodia_41_Scrolls,
    sChozodia_42_Scrolls,
    sChozodia_43_Scrolls,
    sChozodia_44_Scrolls,
    sChozodia_45_Scrolls,
    sChozodia_46_Scrolls,
    sChozodia_47_Scrolls,
    sChozodia_48_Scrolls,
    sChozodia_49_Scrolls,
    sChozodia_50_Scrolls,
    sChozodia_51_Scrolls,
    sChozodia_52_Scrolls,
    sChozodia_53_Scrolls,
    sChozodia_54_Scrolls,
    sChozodia_55_Scrolls,
    sChozodia_56_Scrolls,
    sChozodia_57_Scrolls,
    sChozodia_58_Scrolls,
    sChozodia_59_Scrolls,
    sScroll_Empty
};

/* Copied from src/scroll.c */
static const u8** sAreaScrollPointers[AREA_COUNT] = {
    [AREA_BRINSTAR] = sBrinstarScrolls,
    [AREA_KRAID] = sKraidScrolls,
    [AREA_NORFAIR] = sNorfairScrolls,
    [AREA_RIDLEY] = sRidleyScrolls,
    [AREA_TOURIAN] = sTourianScrolls,
    [AREA_CRATERIA] = sCrateriaScrolls,
    [AREA_CHOZODIA] = sChozodiaScrolls,
    [AREA_TEST] = sScrollPointer_Empty,
    [AREA_TEST_1] = sScrollPointer_Empty,
    [AREA_TEST_2] = sScrollPointer_Empty,
    [AREA_TEST_3] = sScrollPointer_Empty,
};

/* Copied from src/room.c */
const struct Door* sAreaDoorsPointers[AREA_ENTRY_COUNT] = {
    [AREA_BRINSTAR] = sBrinstarDoors,
    [AREA_KRAID] = sKraidDoors,
    [AREA_NORFAIR] = sNorfairDoors,
    [AREA_RIDLEY] = sRidleyDoors,
    [AREA_TOURIAN] = sTourianDoors,
    [AREA_CRATERIA] = sCrateriaDoors,
    [AREA_CHOZODIA] = sChozodiaDoors,
#ifdef DEBUG
    [AREA_TEST] = sTestDoors,
    [AREA_TEST_1] = sTest123Doors,
    [AREA_TEST_2] = sTest123Doors,
    [AREA_TEST_3] = sTest123Doors,
#endif // DEBUG
};

const int sAreaDoorsCount[AREA_ENTRY_COUNT] = {
    [AREA_BRINSTAR] = TC_LENGTHOF(sBrinstarDoors),
    [AREA_KRAID] = TC_LENGTHOF(sKraidDoors),
    [AREA_NORFAIR] = TC_LENGTHOF(sNorfairDoors),
    [AREA_RIDLEY] = TC_LENGTHOF(sRidleyDoors),
    [AREA_TOURIAN] = TC_LENGTHOF(sTourianDoors),
    [AREA_CRATERIA] = TC_LENGTHOF(sCrateriaDoors),
    [AREA_CHOZODIA] = TC_LENGTHOF(sChozodiaDoors),
#ifdef DEBUG
    [AREA_TEST] = TC_LENGTHOF(sTestDoors),
    [AREA_TEST_1] = TC_LENGTHOF(sTest123Doors),
    [AREA_TEST_2] = TC_LENGTHOF(sTest123Doors),
    [AREA_TEST_3] = TC_LENGTHOF(sTest123Doors),
#endif // DEBUG
};

/* Copied from src/room.c */
const struct RoomEntryRom* sAreaRoomEntryPointers[AREA_ENTRY_COUNT] = {
    [AREA_BRINSTAR] = sBrinstarRoomEntries,
    [AREA_KRAID] = sKraidRoomEntries,
    [AREA_NORFAIR] = sNorfairRoomEntries,
    [AREA_RIDLEY] = sRidleyRoomEntries,
    [AREA_TOURIAN] = sTourianRoomEntries,
    [AREA_CRATERIA] = sCrateriaRoomEntries,
    [AREA_CHOZODIA] = sChozodiaRoomEntries,
#ifdef DEBUG
    [AREA_TEST] = sTestRoomEntries,
    [AREA_TEST_1] = sTest1RoomEntries,
    [AREA_TEST_2] = sTest2RoomEntries,
    [AREA_TEST_3] = sTest3RoomEntries,
#endif // DEBUG
};

const int sAreaRoomEntryCount[AREA_ENTRY_COUNT] = {
    [AREA_BRINSTAR] = TC_LENGTHOF(sBrinstarRoomEntries),
    [AREA_KRAID] = TC_LENGTHOF(sKraidRoomEntries),
    [AREA_NORFAIR] = TC_LENGTHOF(sNorfairRoomEntries),
    [AREA_RIDLEY] = TC_LENGTHOF(sRidleyRoomEntries),
    [AREA_TOURIAN] = TC_LENGTHOF(sTourianRoomEntries),
    [AREA_CRATERIA] = TC_LENGTHOF(sCrateriaRoomEntries),
    [AREA_CHOZODIA] = TC_LENGTHOF(sChozodiaRoomEntries),
#ifdef DEBUG
    [AREA_TEST] = TC_LENGTHOF(sTestRoomEntries),
    [AREA_TEST_1] = TC_LENGTHOF(sTest1RoomEntries),
    [AREA_TEST_2] = TC_LENGTHOF(sTest2RoomEntries),
    [AREA_TEST_3] = TC_LENGTHOF(sTest3RoomEntries),
#endif // DEBUG
};

static int countObjects(const struct SpriteSpawn* objects)
{
    int i = 0;
    while (objects[i].id != UCHAR_MAX) i++;
    return i;
}

const TcData* getData(void)
{
    static TcData data;
    static int initialized = 0;

    if (!initialized)
    {
        initialized = 1;

        data.areasCount = AREA_ENTRY_COUNT;
        data.areas = calloc(data.areasCount, sizeof(data.areas[0]));

        for (int areaId = 0; areaId < data.areasCount; areaId++) {
            TcArea* area = &data.areas[areaId];
            int* doorIdInRoom = calloc(sAreaDoorsCount[areaId], sizeof(int));
            int* roomDoorsCount = calloc(sAreaRoomEntryCount[areaId], sizeof(int));

            /* Extract per-room information from the area's doors. */
            for (int doorIter = 0; doorIter < sAreaDoorsCount[areaId]; doorIter++) {
                int roomId = sAreaDoorsPointers[areaId][doorIter].sourceRoom;
                doorIdInRoom[doorIter] = roomDoorsCount[roomId];
                roomDoorsCount[roomId]++;
            }

            area->id = areaId;
            area->name = strdup(getAreaNick(areaId));
            area->roomsCount = sAreaRoomEntryCount[areaId];
            area->rooms = calloc(sAreaRoomEntryCount[areaId], sizeof(area->rooms[0]));

            for (int roomId = 0; roomId < sAreaRoomEntryCount[areaId]; roomId++) {
                TcRoom* room = &area->rooms[roomId];
                const struct RoomEntryRom* roomEntry = &sAreaRoomEntryPointers[areaId][roomId];

                room->id = roomId;
                room->areaId = areaId;
                room->mapX = roomEntry->mapX;
                room->mapY = roomEntry->mapY;
                room->tilesetId = roomEntry->tileset;

                // Load clipdata, mandatory, RLE
                assert(roomEntry->pClipData != sBackground_Empty);
                room->clipDataLayer = tcTileLayerNewFromRle(roomEntry->pClipData);

                // Load BG0, optional, either RLE or LZ77
                if (roomEntry->bg0Prop & BG_PROP_RLE_COMPRESSED)
                {
                    assert(roomEntry->pBg0Data != sBackground_Empty);
                    room->bg0Layer = tcTileLayerNewFromRle(roomEntry->pBg0Data);
                }
                else if (roomEntry->bg0Prop & BG_PROP_LZ77_COMPRESSED)
                {
                    assert(roomEntry->pBg0Data != sBackground_Empty);
                    room->bg0Layer = tcTileLayerNewFromLz77(roomEntry->pBg0Data);
                }
                else
                {
                    assert(roomEntry->pBg0Data == sBackground_Empty);
                }

                // Load BG1, mandatory, RLE
                assert(roomEntry->pBg1Data != sBackground_Empty);
                room->bg1Layer = tcTileLayerNewFromRle(roomEntry->pBg1Data);

                // Load BG2, optional, RLE
                if (roomEntry->bg2Prop & BG_PROP_RLE_COMPRESSED)
                {
                    assert(roomEntry->pBg2Data != sBackground_Empty);
                    room->bg2Layer = tcTileLayerNewFromRle(roomEntry->pBg2Data);
                }
                else if (roomEntry->bg2Prop & BG_PROP_LZ77_COMPRESSED)
                {
                    assert(roomEntry->pBg2Data == sBackground_Empty);
                }

                // Load BG3, mandatory, LZ77
                assert(roomEntry->pBg3Data != sBackground_Empty);
                room->bg3Layer = tcTileLayerNewFromLz77(roomEntry->pBg3Data);

                switch (roomEntry->bg3Scrolling) {
                case BG3_SCROLLING_NONE:
                    room->bg3ScrollingX = 0.0;
                    room->bg3ScrollingY = 0.0;
                    break;
                case BG3_SCROLLING_X_ONLY_HALVED:
                    room->bg3ScrollingX = 0.5;
                    room->bg3ScrollingY = 0.0;
                    break;
                case BG3_SCROLLING_Y_ONLY_HALVED:
                    room->bg3ScrollingX = 0.0;
                    room->bg3ScrollingY = 0.5;
                    break;
                case BG3_SCROLLING_HALVED:
                    room->bg3ScrollingX = 0.5;
                    room->bg3ScrollingY = 0.5;
                    break;
                case BG3_SCROLLING_Y_HALVED:
                    room->bg3ScrollingX = 1.0;
                    room->bg3ScrollingY = 0.5;
                    break;
                case BG3_SCROLLING_X_HALVED:
                    room->bg3ScrollingX = 0.5;
                    room->bg3ScrollingY = 1.0;
                    break;
                case BG3_SCROLLING_NORMAL:
                    room->bg3ScrollingX = 1.0;
                    room->bg3ScrollingY = 1.0;
                    break;
                default:
                    assert(false);
                    break;
                };

                room->transparency = getTransparencyEvaFlagsNick(roomEntry->transparency);
                room->bg0Priority = roomEntry->transparency & (~TRANSPARENCY_USE_BG0_PRIORITY_MASK);
                room->effect = getRoomEffectNick(roomEntry->effect);
                room->effectY = roomEntry->effectY;
                room->music = getSoundNick(roomEntry->musicTrack);

                for (int scrollIter = 0; sAreaScrollPointers[areaId][scrollIter] != sScroll_Empty; scrollIter++) {
                    /* Ensures there is at most one scrolls set per room. */
                    assert(room->scrolls == NULL || sAreaScrollPointers[areaId][scrollIter][0] != roomId);

                    if (sAreaScrollPointers[areaId][scrollIter][0] == roomId) {
                        room->scrollsCount = sAreaScrollPointers[areaId][scrollIter][1];
                        /* FIXME Have a custom type for the scrolls. */
                        room->scrolls = (const TcScroll*)&sAreaScrollPointers[areaId][scrollIter][2];
                    }
                }

                room->doorsCount = roomDoorsCount[roomId];
                room->doors = calloc(room->doorsCount, sizeof(room->doors[0]));
                for (int doorIter = 0; doorIter < sAreaDoorsCount[areaId]; doorIter++) {
                    const struct Door* doorEntry = &sAreaDoorsPointers[areaId][doorIter];

                    if (doorEntry->sourceRoom == roomId) {
                        int doorId = doorIdInRoom[doorIter];
                        TcDoor* door = &room->doors[doorId];

                        door->id = doorId;
                        /* FIXME Extract relevant information from the door type. */
                        door->type = doorEntry->type;
                        door->bounds[TC_BOUND_LEFT] = doorEntry->xStart;
                        door->bounds[TC_BOUND_RIGHT] = doorEntry->xEnd;
                        door->bounds[TC_BOUND_TOP] = doorEntry->yStart;
                        door->bounds[TC_BOUND_BOTTOM] = doorEntry->yEnd;
                        door->toRoom = sAreaDoorsPointers[areaId][doorEntry->destinationDoor].sourceRoom;
                        door->toDoor = doorIdInRoom[doorEntry->destinationDoor];
                        door->exit[TC_COORD_X] = doorEntry->xExit;
                        door->exit[TC_COORD_Y] = doorEntry->yExit;
                    }
                }

                /* FIXME Extract the object sets and the objects */
                room->defaultObjectsCount = countObjects(roomEntry->pDefaultSpriteLayer);
                room->defaultObjects = calloc(room->defaultObjectsCount, sizeof(room->defaultObjects[0]));
                for (int i = 0; i < room->defaultObjectsCount; i++) {
                    room->defaultObjects[i].kind = roomEntry->pDefaultSpriteLayer[i].id;
                    room->defaultObjects[i].x = roomEntry->pDefaultSpriteLayer[i].x * 16;
                    room->defaultObjects[i].y = roomEntry->pDefaultSpriteLayer[i].y * 16;
                }

                if (roomEntry->firstSpriteLayerEvent != EVENT_NONE) {
                    room->firstObjectsCount = countObjects(roomEntry->pFirstSpriteLayer);
                    room->firstObjects = calloc(room->firstObjectsCount, sizeof(room->firstObjects[0]));
                    for (int i = 0; i < room->firstObjectsCount; i++) {
                        room->firstObjects[i].kind = roomEntry->pFirstSpriteLayer[i].id;
                        room->firstObjects[i].x = roomEntry->pFirstSpriteLayer[i].x * 16;
                        room->firstObjects[i].y = roomEntry->pFirstSpriteLayer[i].y * 16;
                    }
                }

                if (roomEntry->secondSpriteLayerEvent != EVENT_NONE) {
                    room->secondObjectsCount = countObjects(roomEntry->pSecondSpriteLayer);
                    room->secondObjects = calloc(room->secondObjectsCount, sizeof(room->secondObjects[0]));
                    for (int i = 0; i < room->secondObjectsCount; i++) {
                        room->secondObjects[i].kind = roomEntry->pSecondSpriteLayer[i].id;
                        room->secondObjects[i].x = roomEntry->pSecondSpriteLayer[i].x * 16;
                        room->secondObjects[i].y = roomEntry->pSecondSpriteLayer[i].y * 16;
                    }
                }
            }

            free(roomDoorsCount);
            free(doorIdInRoom);
        }
    }

    return &data;
}
