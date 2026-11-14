#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "tc_data.h"
#include "tc_enum_nick.h"
#include "tc_macros.h"

#include "constants/connection.h"
#include "constants/transparency.h"
#include "data/animated_graphics_data.h"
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
#include "data/spriteset.h"
#include "data/tilesets/tilesets_set1.h"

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

/* Copied from src/sprite.c */
#define MAX_AMOUNT_OF_SPRITESET 114

/* Copied from src/sprite.c */
static const u8* sSpritesetPointers[MAX_AMOUNT_OF_SPRITESET] = {
    sSpriteset0,
    sSpriteset1,
    sSpriteset2,
    sSpriteset3,
    sSpriteset4,
    sSpriteset5,
    sSpriteset6,
    sSpriteset7,
    sSpriteset8,
    sSpriteset9,
    sSpriteset10,
    sSpriteset11,
    sSpriteset12,
    sSpriteset13,
    sSpriteset14,
    sSpriteset15,
    sSpriteset16,
    sSpriteset17,
    sSpriteset18,
    sSpriteset19,
    sSpriteset20,
    sSpriteset21,
    sSpriteset22,
    sSpriteset23,
    sSpriteset24,
    sSpriteset25,
    sSpriteset26,
    sSpriteset27,
    sSpriteset28,
    sSpriteset29,
    sSpriteset30,
    sSpriteset31,
    sSpriteset32,
    sSpriteset33,
    sSpriteset34,
    sSpriteset35,
    sSpriteset36,
    sSpriteset37,
    sSpriteset38,
    sSpriteset39,
    sSpriteset40,
    sSpriteset41,
    sSpriteset42,
    sSpriteset43,
    sSpriteset44,
    sSpriteset45,
    sSpriteset46,
    sSpriteset47,
    sSpriteset48,
    sSpriteset49,
    sSpriteset50,
    sSpriteset51,
    sSpriteset52,
    sSpriteset53,
    sSpriteset54,
    sSpriteset55,
    sSpriteset56,
    sSpriteset57,
    sSpriteset58,
    sSpriteset59,
    sSpriteset60,
    sSpriteset61,
    sSpriteset62,
    sSpriteset63,
    sSpriteset64,
    sSpriteset65,
    sSpriteset66,
    sSpriteset67,
    sSpriteset68,
    sSpriteset69,
    sSpriteset70,
    sSpriteset71,
    sSpriteset72,
    sSpriteset73,
    sSpriteset74,
    sSpriteset75,
    sSpriteset76,
    sSpriteset77,
    sSpriteset78,
    sSpriteset79,
    sSpriteset80,
    sSpriteset81,
    sSpriteset82,
    sSpriteset83,
    sSpriteset84,
    sSpriteset85,
    sSpriteset86,
    sSpriteset87,
    sSpriteset88,
    sSpriteset89,
    sSpriteset90,
    sSpriteset91,
    sSpriteset92,
    sSpriteset93,
    sSpriteset94,
    sSpriteset95,
    sSpriteset96,
    sSpriteset97,
    sSpriteset98,
    sSpriteset99,
    sSpriteset100,
    sSpriteset101,
    sSpriteset102,
    sSpriteset103,
    sSpriteset104,
    sSpriteset105,
    sSpriteset106,
    sSpriteset107,
    sSpriteset108,
    sSpriteset109,
    sSpriteset110,
    sSpriteset111,
    sSpriteset112,
    sSpriteset113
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

/* FIXME Backgrounds are mostly per-area, maybe keep it that way, with some
 * extra common ones? */
const struct {
    const uint8_t* data;
    const char* name;
} backgrounds[] = {
    /* Used with different graphics, but always fully covered by other layers,
     * and hence always invisible to the player. */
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
    /* Unused. */
    { sKraid_Bg3_1, "kraid_bg3_1" },
    { sKraid_Bg3_2, "kraid_bg3_2" },
    { sKraid_Bg3_3, "kraid_bg3_3" },
    { sKraid_Bg3_4, "kraid_bg3_4" },
    { sNorfair_Bg3_0, "norfair_bg3_0" },
    { sNorfair_Bg3_1, "norfair_bg3_1" },
    /* Used with two different graphics, but the used parts are the same:
     * sTileset_1_Bg_Gfx and sTileset_30_Bg_Gfx. */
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

int tcBackgroundFindId(const u8* bg3Data)
{
    for (int i = 0; i < TC_LENGTHOF(backgrounds); i++)
    {
        if (backgrounds[i].data == bg3Data)
            return i;
    }

    assert(false);

    return 0;
}

int tcBackgroundFindTileset(const u8* bg3Data)
{
    for (int areaId = 0; areaId < AREA_ENTRY_COUNT; areaId++)
        for (int roomId = 0; roomId < sAreaRoomEntryCount[areaId]; roomId++)
        {
            const struct RoomEntryRom* roomEntry = &sAreaRoomEntryPointers[areaId][roomId];
            if (roomEntry->pBg3Data == bg3Data)
                return roomEntry->tileset;
        }

    /* Unused. */
    if (sKraid_Bg3_1)
        return 0;

    assert(false);

    return 0;
}

static void extractObjects(const struct SpriteSpawn* spawns, int objectset, TcObject** objects, int* objectsCount)
{
    /* In theory id, x and y should all be UCHAR_MAX in a terminator and only
     * there, but the game checks for y so let's do the same. */
    for (*objectsCount = 0; spawns[*objectsCount].y != UCHAR_MAX; *objectsCount += 1);

    *objects = calloc(*objectsCount, sizeof((*objects)[0]));

    for (int i = 0; i < *objectsCount; i++)
    {
        /* FIXME Find and document what that offset is. */
        /* The ids seem to always be offset by 17 for some reason, the last 17
         * tiles look like junk. */
        (*objects)[i].kind = strdup(getObjectNick(sSpritesetPointers[objectset][(spawns[i].id - 17) * 2]));
        (*objects)[i].x = spawns[i].x * 16;
        (*objects)[i].y = spawns[i].y * 16;
    }
}

float tcGetOpacity(Transparency transparency)
{
    switch (transparency & TRANSPARENCY_USE_BG0_PRIORITY_MASK)
    {
    case TRANSPARENCY_NONE:
        return (float)0x10;
    case TRANSPARENCY_EVA_07:
        return(float)0x7 / (float)0x10;
    case TRANSPARENCY_EVA_0A:
        return(float)0xa / (float)0x10;
    case TRANSPARENCY_EVA_0D:
        return(float)0xd / (float)0x10;
    case TRANSPARENCY_EVA_10:
        return(float)0x10 / (float)0x10;
    case TRANSPARENCY_EVB_00:
        return(float)(0x10 - 0x0) / (float)0x10;
    case TRANSPARENCY_EVB_03:
        return(float)(0x10 - 0x3) / (float)0x10;
    case TRANSPARENCY_EVB_06:
        return(float)(0x10 - 0x6) / (float)0x10;
    case TRANSPARENCY_EVB_09:
        return(float)(0x10 - 0x9) / (float)0x10;
    case TRANSPARENCY_EVB_0B:
        return(float)(0x10 - 0xb) / (float)0x10;
    case TRANSPARENCY_EVB_0D:
        return(float)(0x10 - 0xd) / (float)0x10;
    case TRANSPARENCY_EVB_10:
        return(float)(0x10 - 0x10) / (float)0x10;
    /* Unused. */
    case TRANSPARENCY_04:
    default:
        assert(false);
        return (float)0x10;
    }
}

float tcGetBlendAdd(Transparency transparency)
{
    switch (transparency & TRANSPARENCY_USE_BG0_PRIORITY_MASK)
    {
    case TRANSPARENCY_NONE:
        return false;
    case TRANSPARENCY_EVA_07:
    case TRANSPARENCY_EVA_0A:
    case TRANSPARENCY_EVA_0D:
    case TRANSPARENCY_EVA_10:
        return true;
    case TRANSPARENCY_EVB_00:
    case TRANSPARENCY_EVB_03:
    case TRANSPARENCY_EVB_06:
    case TRANSPARENCY_EVB_09:
    case TRANSPARENCY_EVB_0B:
    case TRANSPARENCY_EVB_0D:
    case TRANSPARENCY_EVB_10:
        return false;
    /* Unused. */
    case TRANSPARENCY_04:
    default:
        assert(false);
        return false;
    }
}

const TcData* tcGetData(void)
{
    static TcData data;
    static int initialized = 0;

    if (!initialized)
    {
        initialized = 1;

        data.areasCount = AREA_ENTRY_COUNT;
        data.areas = calloc(data.areasCount, sizeof(data.areas[0]));

        for (int areaId = 0; areaId < data.areasCount; areaId++)
        {
            TcArea* area = &data.areas[areaId];
            int* doorIdInRoom = calloc(sAreaDoorsCount[areaId], sizeof(int));
            int* roomDoorsCount = calloc(sAreaRoomEntryCount[areaId], sizeof(int));

            /* Extract per-room information from the area's doors. */
            for (int doorIter = 0; doorIter < sAreaDoorsCount[areaId]; doorIter++)
            {
                int roomId = sAreaDoorsPointers[areaId][doorIter].sourceRoom;
                doorIdInRoom[doorIter] = roomDoorsCount[roomId];
                roomDoorsCount[roomId]++;
            }

            area->id = areaId;
            area->name = strdup(getAreaNick(areaId));
            area->roomsCount = sAreaRoomEntryCount[areaId];
            area->rooms = calloc(sAreaRoomEntryCount[areaId], sizeof(area->rooms[0]));

            for (int roomId = 0; roomId < sAreaRoomEntryCount[areaId]; roomId++)
            {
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

                assert(roomEntry->pBg3Data != sBackground_Empty);
                room->bg3 = tcBackgroundFindId(roomEntry->pBg3Data);

                switch (roomEntry->bg3Scrolling)
                {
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

                room->bg0Opacity = tcGetOpacity(roomEntry->transparency);
                room->bg0BlendAdd = tcGetBlendAdd(roomEntry->transparency);
                room->bg0Priority = roomEntry->transparency & (~TRANSPARENCY_USE_BG0_PRIORITY_MASK);
                room->effect = getRoomEffectNick(roomEntry->effect);
                room->effectY = roomEntry->effectY;
                room->music = getSoundNick(roomEntry->musicTrack);

                for (int scrollIter = 0; sAreaScrollPointers[areaId][scrollIter] != sScroll_Empty; scrollIter++)
                {
                    /* Ensures there is at most one scrolls set per room. */
                    assert(room->scrolls == NULL || sAreaScrollPointers[areaId][scrollIter][0] != roomId);

                    if (sAreaScrollPointers[areaId][scrollIter][0] == roomId)
                    {
                        room->scrollsCount = sAreaScrollPointers[areaId][scrollIter][1];
                        /* FIXME Have a custom type for the scrolls. */
                        room->scrolls = (const TcScroll*)&sAreaScrollPointers[areaId][scrollIter][2];
                    }
                }

                room->doorsCount = roomDoorsCount[roomId];
                room->doors = calloc(room->doorsCount, sizeof(room->doors[0]));
                for (int doorIter = 0; doorIter < sAreaDoorsCount[areaId]; doorIter++)
                {
                    const struct Door* doorEntry = &sAreaDoorsPointers[areaId][doorIter];

                    if (doorEntry->sourceRoom == roomId)
                    {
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

                if (areaId == 0 && roomId == 0)
                {
                    assert(roomEntry->defaultSpriteset == 1);
                    assert(roomEntry->pDefaultSpriteLayer == sBrinstar_0_SpriteLayer0);
                    assert(roomEntry->pDefaultSpriteLayer[0].id == 17);
                    assert(sSpritesetPointers[roomEntry->defaultSpriteset][(roomEntry->pDefaultSpriteLayer[0].id - 17) * 2] == PSPRITE_ZOOMER_YELLOW);
                }

                /* FIXME Extract the object sets and the objects */
                extractObjects(roomEntry->pDefaultSpriteLayer, roomEntry->defaultSpriteset, &room->defaultObjects, &room->defaultObjectsCount);

                if (roomEntry->firstSpriteLayerEvent != EVENT_NONE)
                    extractObjects(roomEntry->pFirstSpriteLayer, roomEntry->firstSpriteset, &room->firstObjects, &room->firstObjectsCount);

                if (roomEntry->secondSpriteLayerEvent != EVENT_NONE)
                    extractObjects(roomEntry->pSecondSpriteLayer, roomEntry->secondSpriteset, &room->secondObjects, &room->secondObjectsCount);
            }

            free(roomDoorsCount);
            free(doorIdInRoom);
        }

        data.backgroundsCount = TC_LENGTHOF(backgrounds);
        data.backgrounds = calloc(data.backgroundsCount, sizeof(data.backgrounds[0]));
        for (int i = 0; i < data.backgroundsCount; i++)
        {
            data.backgrounds[i].id = i;
            data.backgrounds[i].name = strdup(backgrounds[i].name);
            data.backgrounds[i].tileLayer = tcTileLayerNewFromLz77(backgrounds[i].data);
            data.backgrounds[i].tilesetId = tcBackgroundFindTileset(backgrounds[i].data);
        }

        data.animatedPalettesCount = TC_LENGTHOF(sAnimatedPaletteEntries);
        data.animatedPalettes = calloc(data.animatedPalettesCount, sizeof(data.animatedPalettes[0]));
        for (int i = 0; i < data.animatedPalettesCount; i++)
        {
            data.animatedPalettes[i].id = i;
            data.animatedPalettes[i].kind = (TcPaletteAnimationKind)sAnimatedPaletteEntries[i].type;
            data.animatedPalettes[i].durationSeconds = ((double)sAnimatedPaletteEntries[i].framesPerState * (double)sAnimatedPaletteEntries[i].numbersOfStates) / (double)FRAMES_PER_SECOND;
            data.animatedPalettes[i].statesCount = sAnimatedPaletteEntries[i].numbersOfStates;
            /* FIXME Drop? */
            /* data.animatedPalettes[i].framesPerState = sAnimatedPaletteEntries[i].framesPerState; */
            data.animatedPalettes[i].palettePerState = sAnimatedPaletteEntries[i].pPalette;
        }

        data.animatedGraphicsCount = TC_LENGTHOF(sAnimatedGraphicsEntries);
        data.animatedGraphics = calloc(data.animatedGraphicsCount, sizeof(data.animatedGraphics[0]));
        for (int i = 0; i < data.animatedGraphicsCount; i++)
        {
            data.animatedGraphics[i].id = i;
            data.animatedGraphics[i].kind = (TcTileAnimationKind)sAnimatedGraphicsEntries[i].type;
            data.animatedGraphics[i].durationSeconds = ((double)sAnimatedGraphicsEntries[i].framesPerState * (double)sAnimatedGraphicsEntries[i].numberOfStates) / (double)FRAMES_PER_SECOND;
            data.animatedGraphics[i].statesCount = sAnimatedGraphicsEntries[i].numberOfStates;
            /* FIXME Drop? */
            /* data.animatedGraphics[i].framesPerState = sAnimatedGraphicsEntries[i].framesPerState; */
            data.animatedGraphics[i].graphicsPerState = sAnimatedGraphicsEntries[i].pGraphics;
        }

        assert(TC_LENGTHOF(data.animatedTilesets[0].animatedGraphicsIds) == TC_LENGTHOF(gAnimatedGraphicsData));
        data.animatedTilesetsCount = TC_LENGTHOF(sAnimatedTilesetEntries);
        data.animatedTilesets = calloc(data.animatedTilesetsCount, sizeof(data.animatedTilesets[0]));
        for (int i = 0; i < data.animatedTilesetsCount; i++)
        {
            data.animatedTilesets[i].id = i;
            for (int j = 0; j < TC_LENGTHOF(gAnimatedGraphicsData); j++)
            {
                /* There are 3 bytes for each animated tileset, but only the
                 * first one is used, the other two are always zero. */
                data.animatedTilesets[i].animatedGraphicsIds[j] = sAnimatedTilesetEntries[i][j * 3];
            }
        }
    }

    return &data;
}
