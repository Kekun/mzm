#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tiled_data.h"
#include "tiled_enum_nick.h"
#include "tiled_macros.h"

#include "constants/connection.h"
#include "constants/transparency.h"
#include "data/animated_graphics_data.h"
#include "data/clipdata_data.h"
#include "data/clipdata_types.h"
#include "data/hatch_data.h"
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
    [AREA_BRINSTAR] = TILED_LENGTHOF(sBrinstarDoors) - 1,
    [AREA_KRAID] = TILED_LENGTHOF(sKraidDoors) - 1,
    [AREA_NORFAIR] = TILED_LENGTHOF(sNorfairDoors) - 1,
    [AREA_RIDLEY] = TILED_LENGTHOF(sRidleyDoors) - 1,
    [AREA_TOURIAN] = TILED_LENGTHOF(sTourianDoors) - 1,
    [AREA_CRATERIA] = TILED_LENGTHOF(sCrateriaDoors) - 1,
    [AREA_CHOZODIA] = TILED_LENGTHOF(sChozodiaDoors) - 1,
#ifdef DEBUG
    [AREA_TEST] = TILED_LENGTHOF(sTestDoors) - 1,
    [AREA_TEST_1] = TILED_LENGTHOF(sTest123Doors) - 1,
    [AREA_TEST_2] = TILED_LENGTHOF(sTest123Doors) - 1,
    [AREA_TEST_3] = TILED_LENGTHOF(sTest123Doors) - 1,
#endif // DEBUG
};

/* Copied from src/connection.c */
static const struct HatchLockEvent* sHatchLockEventsPointers[AREA_NORMAL_COUNT] = {
    [AREA_BRINSTAR] = sHatchLockEventsBrinstar,
    [AREA_KRAID] = sHatchLockEventsKraid,
    [AREA_NORFAIR] = sHatchLockEventsCrateria,
    [AREA_RIDLEY] = sHatchLockEventsCrateria,
    [AREA_TOURIAN] = sHatchLockEventsCrateria,
    [AREA_CRATERIA] = sHatchLockEventsCrateria,
    [AREA_CHOZODIA] = sHatchLockEventsChozodia
};

static const int sHatchLockEventsCount[AREA_NORMAL_COUNT] = {
    [AREA_BRINSTAR] = TILED_LENGTHOF(sHatchLockEventsBrinstar),
    [AREA_KRAID] = TILED_LENGTHOF(sHatchLockEventsKraid),
    [AREA_NORFAIR] = TILED_LENGTHOF(sHatchLockEventsCrateria),
    [AREA_RIDLEY] = TILED_LENGTHOF(sHatchLockEventsCrateria),
    [AREA_TOURIAN] = TILED_LENGTHOF(sHatchLockEventsCrateria),
    [AREA_CRATERIA] = TILED_LENGTHOF(sHatchLockEventsCrateria),
    [AREA_CHOZODIA] = TILED_LENGTHOF(sHatchLockEventsChozodia),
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
    [AREA_BRINSTAR] = TILED_LENGTHOF(sBrinstarRoomEntries),
    [AREA_KRAID] = TILED_LENGTHOF(sKraidRoomEntries),
    [AREA_NORFAIR] = TILED_LENGTHOF(sNorfairRoomEntries),
    [AREA_RIDLEY] = TILED_LENGTHOF(sRidleyRoomEntries),
    [AREA_TOURIAN] = TILED_LENGTHOF(sTourianRoomEntries),
    [AREA_CRATERIA] = TILED_LENGTHOF(sCrateriaRoomEntries),
    [AREA_CHOZODIA] = TILED_LENGTHOF(sChozodiaRoomEntries),
#ifdef DEBUG
    [AREA_TEST] = TILED_LENGTHOF(sTestRoomEntries),
    [AREA_TEST_1] = TILED_LENGTHOF(sTest1RoomEntries),
    [AREA_TEST_2] = TILED_LENGTHOF(sTest2RoomEntries),
    [AREA_TEST_3] = TILED_LENGTHOF(sTest3RoomEntries),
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
    { sBg3_Empty, "empty" },
    { sBrinstar_Bg3_0, "brinstar_0" },
    { sBrinstar_Bg3_1, "brinstar_1" },
    { sBrinstar_Bg3_2, "brinstar_2" },
    { sBrinstar_Bg3_3, "brinstar_3" },
    { sBrinstar_Bg3_4, "brinstar_4" },
    { sBrinstar_Bg3_5, "brinstar_5" },
    { sBrinstar_Bg3_6, "brinstar_6" },
    { sBrinstar_Bg3_7, "brinstar_7" },
    { sBrinstar_Bg3_8, "brinstar_8" },
    { sBrinstar_Bg3_9, "brinstar_9" },
    { sBrinstar_Bg3_10, "brinstar_10" },
    { sKraid_Bg3_0, "kraid_0" },
    /* Unused. */
    { sKraid_Bg3_1, "kraid_1" },
    { sKraid_Bg3_2, "kraid_2" },
    { sKraid_Bg3_3, "kraid_3" },
    { sKraid_Bg3_4, "kraid_4" },
    { sNorfair_Bg3_0, "norfair_0" },
    { sNorfair_Bg3_1, "norfair_1" },
    /* Used with two different graphics, but the used parts are the same:
     * sTileset_1_Bg_Gfx and sTileset_30_Bg_Gfx. */
    { sNorfair_Bg3_2, "norfair_2" },
    { sNorfair_Bg3_3, "norfair_3" },
    { sNorfair_Bg3_4, "norfair_4" },
    { sNorfair_Bg3_5, "norfair_5" },
    { sNorfair_Bg3_6, "norfair_6" },
    { sNorfair_Bg3_7, "norfair_7" },
    { sNorfair_Bg3_8, "norfair_8" },
    { sNorfair_Bg3_9, "norfair_9" },
    { sNorfair_Bg3_10, "norfair_10" },
    { sNorfair_Bg3_11, "norfair_11" },
    { sRidley_Bg3_0, "ridley_0" },
    { sRidley_Bg3_1, "ridley_1" },
    { sRidley_Bg3_2, "ridley_2" },
    { sRidley_Bg3_3, "ridley_3" },
    { sRidley_Bg3_4, "ridley_4" },
    { sRidley_Bg3_5, "ridley_5" },
    { sTourian_Bg3_0, "tourian_0" },
    { sTourian_Bg3_1, "tourian_1" },
    { sTourian_Bg3_2, "tourian_2" },
    { sTourian_Bg3_3, "tourian_3" },
    { sTourian_Bg3_4, "tourian_4" },
    { sTourian_Bg3_5, "tourian_5" },
    { sCrateria_Bg3_0, "crateria_0" },
    { sCrateria_Bg3_1, "crateria_1" },
    { sCrateria_Bg3_2, "crateria_2" },
    { sCrateria_Bg3_3, "crateria_3" },
    { sCrateria_Bg3_4, "crateria_4" },
    { sCrateria_Bg3_5, "crateria_5" },
    { sCrateria_Bg3_6, "crateria_6" },
    { sChozodia_Bg3_0, "chozodia_0" },
    { sChozodia_Bg3_1, "chozodia_1" },
    { sChozodia_Bg3_2, "chozodia_2" },
    { sChozodia_Bg3_3, "chozodia_3" },
    { sChozodia_Bg3_4, "chozodia_4" },
    { sChozodia_Bg3_5, "chozodia_5" },
    { sChozodia_Bg3_6, "chozodia_6" },
    { sChozodia_Bg3_7, "chozodia_7" },
    { sChozodia_Bg3_8, "chozodia_8" },
    { sChozodia_Bg3_9, "chozodia_9" },
    { sChozodia_Bg3_10, "chozodia_10" },
    { sChozodia_5_Bg3, "chozodia_11" },
    { sMapRoom_Bg3, "map_room" },
    { sSaveRoom_Bg3, "save_room" },
#ifdef DEBUG
    { sTest_Bg3, "test" },
#endif // DEBUG
};

int tiledBackgroundFindId(const u8* bg3Data)
{
    for (int i = 0; i < TILED_LENGTHOF(backgrounds); i++)
    {
        if (backgrounds[i].data == bg3Data)
            return i;
    }

    assert(false);

    return 0;
}

int tiledBackgroundFindTileset(const u8* bg3Data)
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

static void extractObjects(const struct SpriteSpawn* spawns, int objectset, TiledObject** objects, int* objectsCount)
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
        (*objects)[i].kind = strdup(tiledGetObjectNick(sSpritesetPointers[objectset][(spawns[i].id - 17) * 2]));
        (*objects)[i].x = spawns[i].x * 16;
        (*objects)[i].y = spawns[i].y * 16;
    }
}

float tiledGetOpacity(Transparency transparency)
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

float tiledGetBlendAdd(Transparency transparency)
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

bool tiledGetIsHatch(Clipdata clipdata)
{
    switch (clipdata)
    {
    case CLIPDATA_GRAY_DOOR:
    case CLIPDATA_REGULAR_DOOR:
    case CLIPDATA_MISSILE_DOOR:
    case CLIPDATA_SUPER_MISSILE_DOOR:
    case CLIPDATA_POWER_BOMB_DOOR:
        return true;
    default:
        return false;
    }
}

#define TILED_CONNECTION_DOOR "ConnectionDoor"
#define TILED_CONNECTION_GATE "ConnectionGate"
#define TILED_CONNECTION_PATH "ConnectionPath"
#define TILED_CONNECTION_SHAFT "ConnectionShaft"
#define TILED_CONNECTION_ELEVATOR "ConnectionElevator"
#define TILED_HORIZONTAL_DIRECTION "HorizontalDirection"
#define TILED_VERTICAL_DIRECTION "VerticalDirection"
#define TILED_LEFTWARD "Leftward"
#define TILED_RIGHTWARD "Leftward"
#define TILED_UPWARD "Upward"
#define TILED_DOWNWARD "Downward"

const char* tiledGetCustomConnectionKind(DoorType type)
{
    switch (type)
    {
    case DOOR_TYPE_AREA_CONNECTION:
        return "AreaConnection";
    case DOOR_TYPE_NO_HATCH:
        return "NoHatch";
    case DOOR_TYPE_OPEN_HATCH:
        return "OpenHatch";
    case DOOR_TYPE_CLOSED_HATCH:
        return "ClosedHatch";
    case DOOR_TYPE_REMOVE_MOTHER_SHIP:
        return "RemoveMotherShip";
    case DOOR_TYPE_SET_MOTHER_SHIP:
        return "SetMotherShip";
    case DOOR_TYPE_NONE:
    default:
        assert(false);
        return NULL;
    }
}

const char* tiledGetHatchName(Clipdata clipdata)
{
    switch (clipdata)
    {
    case CLIPDATA_GRAY_DOOR:
        return "Locked";
    case CLIPDATA_REGULAR_DOOR:
        return "Normal";
    case CLIPDATA_MISSILE_DOOR:
        return "Missile";
    case CLIPDATA_SUPER_MISSILE_DOOR:
        return "SuperMissile";
    case CLIPDATA_POWER_BOMB_DOOR:
        return "PowerBomb";
    default:
        assert(false);
        return NULL;
    }
}

TiledConnectionInfo tiledGetConnectionInfo(const struct Door* doorEntry, const TiledTileLayer* clipDataLayer)
{
    TiledConnectionInfo info = {0};
    uint8_t doorWidth = doorEntry->xEnd - doorEntry->xStart + 1;
    uint8_t doorHeight = doorEntry->yEnd - doorEntry->yStart + 1;
    /* Doors are shifted by 8 to the right in the code, hence minus 8. */
    uint8_t doorCenterX = (doorWidth * 16) / 2 - 8;
    DoorType typeNoFlags = doorEntry->type & DOOR_TYPE_NO_FLAGS;
    int transitionIndex = doorEntry->xStart + clipDataLayer->width * doorEntry->yStart;
    int transitionLeftIndex = transitionIndex - 1;
    int transitionRightIndex = transitionIndex + 1;
    int transitionUpIndex = transitionIndex - clipDataLayer->width;
    int transitionDownIndex = transitionIndex + clipDataLayer->width;
    int transition = clipDataLayer->data[transitionIndex];
    assert(doorEntry->xStart != 0 && doorEntry->yStart != 0 && typeNoFlags != DOOR_TYPE_NONE);

    info.asCustom.isCustom = true;
    /* FIXME Use a string instead. */
    info.asCustom.kind = tiledGetCustomConnectionKind(typeNoFlags);
    info.asCustom.exitX = doorEntry->xExit;
    info.asCustom.exitY = doorEntry->yExit;

    if (transition == CLIPDATA_DOOR_TRANSITION && doorWidth == 1 && (typeNoFlags == DOOR_TYPE_CLOSED_HATCH || typeNoFlags == DOOR_TYPE_OPEN_HATCH) && doorEntry->xExit == -32 && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionLeftIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionRightIndex]];
        bool hasHatch = tiledGetIsHatch(clipDataLayer->data[transitionLeftIndex]);

        /* The door in Chozodia 46 doesn't have a hatch to let the pirate
         * carrying a power bomb go through. Let's consider it custom. */
        if (!hasHatch)
            return info;

        assert(doorHeight == 4);
        assert(before == CLIPDATA_TYPE_DOOR);
        /* Air likely to let pirates cross doors in Chozodia and Crateria. It doesn't matter anyway. */
        assert(behind == CLIPDATA_TYPE_AIR || behind == CLIPDATA_TYPE_SOLID);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_DOOR;
        info.asClass.hatchName = tiledGetHatchName(clipDataLayer->data[transitionLeftIndex]);
        info.asClass.directionClassName = TILED_HORIZONTAL_DIRECTION;
        info.asClass.directionName = TILED_RIGHTWARD;
        return info;
    } else if (transition == CLIPDATA_DOOR_TRANSITION && doorWidth == 1 && (typeNoFlags == DOOR_TYPE_CLOSED_HATCH || typeNoFlags == DOOR_TYPE_OPEN_HATCH) && doorEntry->xExit == 32 && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionRightIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionLeftIndex]];
        bool hasHatch = tiledGetIsHatch(clipDataLayer->data[transitionRightIndex]);

        assert(hasHatch);
        assert(doorHeight == 4);
        assert(before == CLIPDATA_TYPE_DOOR);
        /* Air likely to let pirates cross doors in Chozodia and Crateria. It doesn't matter anyway. */
        assert(behind == CLIPDATA_TYPE_AIR || behind == CLIPDATA_TYPE_SOLID);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_DOOR;
        info.asClass.hatchName = tiledGetHatchName(clipDataLayer->data[transitionRightIndex]);
        info.asClass.directionClassName = TILED_HORIZONTAL_DIRECTION;
        info.asClass.directionName = TILED_LEFTWARD;
        return info;
    } else if (transition == CLIPDATA_DOOR_TRANSITION && doorWidth == 1 && (typeNoFlags == DOOR_TYPE_NO_HATCH || typeNoFlags == DOOR_TYPE_AREA_CONNECTION) && doorEntry->xExit == -16 && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionLeftIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionRightIndex]];
        bool hasHatch = tiledGetIsHatch(clipDataLayer->data[transitionLeftIndex]);

        assert(!hasHatch);
        assert(before == CLIPDATA_TYPE_AIR || before == CLIPDATA_TYPE_SOLID);
        /* Air likely to let pirates cross doors in Chozodia and Crateria. It doesn't matter anyway. */
        assert(behind == CLIPDATA_TYPE_AIR || behind == CLIPDATA_TYPE_SOLID);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_GATE;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_HORIZONTAL_DIRECTION;
        info.asClass.directionName = TILED_RIGHTWARD;
        return info;
    } else if (transition == CLIPDATA_DOOR_TRANSITION && doorWidth == 1 && (typeNoFlags == DOOR_TYPE_NO_HATCH || typeNoFlags == DOOR_TYPE_AREA_CONNECTION) && doorEntry->xExit == 16 && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionRightIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionLeftIndex]];
        bool hasHatch = tiledGetIsHatch(clipDataLayer->data[transitionRightIndex]);

        assert(!hasHatch);
        assert(before == CLIPDATA_TYPE_AIR || before == CLIPDATA_TYPE_SOLID);
        /* Air likely to let pirates cross doors in Chozodia and Crateria. It doesn't matter anyway. */
        assert(behind == CLIPDATA_TYPE_AIR || behind == CLIPDATA_TYPE_SOLID);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_GATE;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_HORIZONTAL_DIRECTION;
        info.asClass.directionName = TILED_LEFTWARD;
        return info;
    } else if (transition == CLIPDATA_DOOR_TRANSITION && doorWidth == 1 && (typeNoFlags == DOOR_TYPE_NO_HATCH || typeNoFlags == DOOR_TYPE_AREA_CONNECTION) && doorEntry->xExit == -12 && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionLeftIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionRightIndex]];
        bool hasHatch = tiledGetIsHatch(clipDataLayer->data[transitionLeftIndex]);

        /* Two reasons why it can be like this:
         * - It's an open passage to the next room, there isn't a door at all and it's not covered by any graphics.
         * - Samus would end up in the void, this puts her on the edge of the cliff instead. */
        /* FIXME Cliffs could be auto detected, but open passages likely not. Maybe consider them custom for now. */
        assert(!hasHatch);
        assert(before == CLIPDATA_TYPE_AIR);
        /* FIXME Some is solid in Kraid 36 and Kraid 38, why? */
        assert(behind == CLIPDATA_TYPE_AIR || behind == CLIPDATA_TYPE_SOLID || behind == CLIPDATA_TYPE_STOP_ENEMY);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_PATH;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_HORIZONTAL_DIRECTION;
        info.asClass.directionName = TILED_RIGHTWARD;
        return info;
    } else if (transition == CLIPDATA_DOOR_TRANSITION && doorWidth == 1 && (typeNoFlags == DOOR_TYPE_NO_HATCH || typeNoFlags == DOOR_TYPE_AREA_CONNECTION) && doorEntry->xExit == 12 && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionRightIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionLeftIndex]];
        bool hasHatch = tiledGetIsHatch(clipDataLayer->data[transitionRightIndex]);

        /* Two reasons why it can be like this:
         * - It's an open passage to the next room, there isn't a door at all and it's not covered by any graphics.
         * - Samus would end up in the void, this puts her on the edge of the cliff instead. */
        /* FIXME Cliffs could be auto detected, but open passages likely not. Maybe consider them custom for now. */
        assert(!hasHatch);
        assert(before == CLIPDATA_TYPE_AIR || before == CLIPDATA_TYPE_SOLID);
        /* Some is solid in Kraid 5, likely an anomaly, but it doesn't really matter. */
        assert(behind == CLIPDATA_TYPE_AIR || behind == CLIPDATA_TYPE_SOLID);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_PATH;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_HORIZONTAL_DIRECTION;
        info.asClass.directionName = TILED_LEFTWARD;
        return info;
    } else if (transition == CLIPDATA_VERTICAL_DOWN_TRANSITION && typeNoFlags == DOOR_TYPE_NO_HATCH && doorEntry->yExit == -16) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionUpIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionDownIndex]];

        assert(before == CLIPDATA_TYPE_AIR);
        assert(behind == CLIPDATA_TYPE_AIR);
        assert(doorEntry->xExit == doorCenterX);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_SHAFT;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_VERTICAL_DIRECTION;
        info.asClass.directionName = TILED_DOWNWARD;
        return info;
    } else if (transition == CLIPDATA_VERTICAL_UP_TRANSITION && typeNoFlags == DOOR_TYPE_NO_HATCH && doorEntry->yExit == 16) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionDownIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionUpIndex]];

        assert(before == CLIPDATA_TYPE_AIR);
        /* FIXME Why solid? */
        assert(behind == CLIPDATA_TYPE_AIR || behind == CLIPDATA_TYPE_SOLID);
        assert(doorHeight == 1);
        assert(doorEntry->xExit == doorCenterX);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_SHAFT;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_VERTICAL_DIRECTION;
        info.asClass.directionName = TILED_UPWARD;
        return info;
    } else if (transition == CLIPDATA_VERTICAL_DOWN_TRANSITION && typeNoFlags == DOOR_TYPE_AREA_CONNECTION && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionUpIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionDownIndex]];

        assert(before == CLIPDATA_TYPE_AIR);
        assert(behind == CLIPDATA_TYPE_AIR);
        assert(doorWidth == 3);
        assert(doorHeight == 1);
        assert(doorEntry->xExit == doorCenterX);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_ELEVATOR;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_VERTICAL_DIRECTION;
        info.asClass.directionName = TILED_DOWNWARD;
        return info;
    } else if (transition == CLIPDATA_VERTICAL_UP_TRANSITION && typeNoFlags == DOOR_TYPE_AREA_CONNECTION && doorEntry->yExit == 0) {
        ClipdataType before = sClipdataCollisionTypes[clipDataLayer->data[transitionDownIndex]];
        ClipdataType behind = sClipdataCollisionTypes[clipDataLayer->data[transitionUpIndex]];

        assert(before == CLIPDATA_TYPE_AIR);
        assert(behind == CLIPDATA_TYPE_AIR);
        /* All elevators are 3 blocks wide except the exit elevator of Tourian 5
         * and Tourian 8 which is only 1. Let's not define elevators by their
         * width but by the fact their exit is centered on them horizontally. */
        assert(doorWidth == 3 || doorWidth == 1);
        assert(doorHeight == 1);
        assert(doorEntry->xExit == doorCenterX);

        info.asClass.isCustom = false;
        info.asClass.className = TILED_CONNECTION_ELEVATOR;
        info.asClass.hatchName = NULL;
        info.asClass.directionClassName = TILED_VERTICAL_DIRECTION;
        info.asClass.directionName = TILED_UPWARD;
        return info;
    }

    return info;
}

const TiledData* tiledGetData(void)
{
    static TiledData data;
    static int initialized = 0;

    if (!initialized)
    {
        initialized = 1;

        data.areasCount = AREA_ENTRY_COUNT;
        data.areas = calloc(data.areasCount, sizeof(data.areas[0]));

        /* Extract per-room information from the area's doors.
         * Needs to be done before handling cross-area connections. */
        for (int areaId = 0; areaId < data.areasCount; areaId++)
        {
            TiledArea* area = &data.areas[areaId];

            area->doorIdInRoom = calloc(sAreaDoorsCount[areaId], sizeof(int));
            area->roomDoorsCount = calloc(sAreaRoomEntryCount[areaId], sizeof(int));

            for (int doorIter = 0; doorIter < sAreaDoorsCount[areaId]; doorIter++)
            {
                int roomId = sAreaDoorsPointers[areaId][doorIter].sourceRoom;
                area->doorIdInRoom[doorIter] = area->roomDoorsCount[roomId];
                area->roomDoorsCount[roomId]++;
            }
        }

        for (int areaId = 0; areaId < data.areasCount; areaId++)
        {
            TiledArea* area = &data.areas[areaId];

            area->id = areaId;
            area->name = strdup(tiledGetAreaNick(areaId));
            area->roomsCount = sAreaRoomEntryCount[areaId];
            area->rooms = calloc(sAreaRoomEntryCount[areaId], sizeof(area->rooms[0]));

            for (int roomId = 0; roomId < sAreaRoomEntryCount[areaId]; roomId++)
            {
                TiledRoom* room = &area->rooms[roomId];
                const struct RoomEntryRom* roomEntry = &sAreaRoomEntryPointers[areaId][roomId];

                room->id = roomId;
                room->areaId = areaId;
                room->mapX = roomEntry->mapX;
                room->mapY = roomEntry->mapY;
                room->tilesetId = roomEntry->tileset;

                // Load clipdata, mandatory, RLE
                assert(roomEntry->pClipData != sBackground_Empty);
                room->clipDataLayer = tiledTileLayerNewFromRle(roomEntry->pClipData);

                // Load BG0, optional, either RLE or LZ77
                if (roomEntry->bg0Prop & BG_PROP_RLE_COMPRESSED)
                {
                    assert(roomEntry->pBg0Data != sBackground_Empty);
                    room->bg0Layer = tiledTileLayerNewFromRle(roomEntry->pBg0Data);
                }
                else if (roomEntry->bg0Prop & BG_PROP_LZ77_COMPRESSED)
                {
                    assert(roomEntry->pBg0Data != sBackground_Empty);
                    room->bg0Layer = tiledTileLayerNewFromLz77(roomEntry->pBg0Data);
                }
                else
                {
                    assert(roomEntry->pBg0Data == sBackground_Empty);
                }

                // Load BG1, mandatory, RLE
                assert(roomEntry->pBg1Data != sBackground_Empty);
                room->bg1Layer = tiledTileLayerNewFromRle(roomEntry->pBg1Data);

                // Load BG2, optional, RLE
                if (roomEntry->bg2Prop & BG_PROP_RLE_COMPRESSED)
                {
                    assert(roomEntry->pBg2Data != sBackground_Empty);
                    room->bg2Layer = tiledTileLayerNewFromRle(roomEntry->pBg2Data);
                }
                else if (roomEntry->bg2Prop & BG_PROP_LZ77_COMPRESSED)
                {
                    assert(roomEntry->pBg2Data == sBackground_Empty);
                }

                assert(roomEntry->pBg3Data != sBackground_Empty);
                room->bg3 = tiledBackgroundFindId(roomEntry->pBg3Data);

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

                room->bg0Opacity = tiledGetOpacity(roomEntry->transparency);
                room->bg0BlendAdd = tiledGetBlendAdd(roomEntry->transparency);
                room->bg0Priority = roomEntry->transparency & (~TRANSPARENCY_USE_BG0_PRIORITY_MASK);
                room->effect = tiledGetRoomEffectNick(roomEntry->effect);
                room->effectY = roomEntry->effectY;
                room->music = tiledGetSoundNick(roomEntry->musicTrack);

                for (int scrollIter = 0; sAreaScrollPointers[areaId][scrollIter] != sScroll_Empty; scrollIter++)
                {
                    /* Ensures there is at most one scrolls set per room. */
                    assert(room->scrolls == NULL || sAreaScrollPointers[areaId][scrollIter][0] != roomId);

                    if (sAreaScrollPointers[areaId][scrollIter][0] == roomId)
                    {
                        room->scrollsCount = sAreaScrollPointers[areaId][scrollIter][1];
                        /* FIXME Have a custom type for the scrolls. */
                        room->scrolls = (const TiledScroll*)&sAreaScrollPointers[areaId][scrollIter][2];
                    }
                }

                room->connectionsCount = area->roomDoorsCount[roomId];
                room->connections = calloc(room->connectionsCount, sizeof(room->connections[0]));
                for (int doorIter = 0; doorIter < sAreaDoorsCount[areaId]; doorIter++)
                {
                    const struct Door* doorEntry = &sAreaDoorsPointers[areaId][doorIter];
                    int connectionId = area->doorIdInRoom[doorIter];
                    TiledConnection* connection = &room->connections[connectionId];
                    int toAreaId = areaId;
                    TiledArea* toArea = area;

                    if (doorEntry->sourceRoom != roomId)
                        continue;

                    if ((doorEntry->type & DOOR_TYPE_NO_FLAGS) == DOOR_TYPE_AREA_CONNECTION)
                        for (int areaConnectionIter = 0; sAreaConnections[areaConnectionIter][AREA_CONNECTION_FIELD_SOURCE_AREA] != AREA_NONE; areaConnectionIter++)
                            if (sAreaConnections[areaConnectionIter][AREA_CONNECTION_FIELD_SOURCE_AREA] == areaId && sAreaConnections[areaConnectionIter][AREA_CONNECTION_FIELD_SOURCE_DOOR] == doorIter)
                            {
                                toAreaId = sAreaConnections[areaConnectionIter][AREA_CONNECTION_FIELD_DESTINATION_AREA];
                                toArea = &data.areas[toAreaId];
                                break;
                            }

                    connection->id = connectionId;
                    /* FIXME Extract relevant information from the door type. */
                    connection->bounds[TILED_BOUND_LEFT] = doorEntry->xStart;
                    connection->bounds[TILED_BOUND_RIGHT] = doorEntry->xEnd;
                    connection->bounds[TILED_BOUND_TOP] = doorEntry->yStart;
                    connection->bounds[TILED_BOUND_BOTTOM] = doorEntry->yEnd;
                    connection->toArea = toAreaId;
                    connection->toRoom = sAreaDoorsPointers[toAreaId][doorEntry->destinationDoor].sourceRoom;
                    connection->toConnection = toArea->doorIdInRoom[doorEntry->destinationDoor];
                    connection->hasEvent = (doorEntry->type & DOOR_TYPE_LOAD_EVENT_BASED_ROOM) != 0;
                    connection->exit[TILED_COORD_X] = doorEntry->xExit;
                    connection->exit[TILED_COORD_Y] = doorEntry->yExit;
                    connection->info = tiledGetConnectionInfo(doorEntry, room->clipDataLayer);

                    asprintf(&connection->name, "to_%s_%d_%d", tiledGetAreaNick(toAreaId), connection->toRoom, connection->toConnection);
                    asprintf(&connection->toRoomRelPath, "..\\/%s\\/%s_%d.tmj", tiledGetAreaNick(toAreaId), tiledGetAreaNick(toAreaId), connection->toRoom);
                    asprintf(&connection->toConnectionName, "to_%s_%d_%d", tiledGetAreaNick(areaId), roomId, connectionId);
                }

                /* FIXME Extract the object sets and the objects */
                extractObjects(roomEntry->pDefaultSpriteLayer, roomEntry->defaultSpriteset, &room->defaultObjects, &room->defaultObjectsCount);

                if (roomEntry->firstSpriteLayerEvent != EVENT_NONE)
                    extractObjects(roomEntry->pFirstSpriteLayer, roomEntry->firstSpriteset, &room->firstObjects, &room->firstObjectsCount);

                if (roomEntry->secondSpriteLayerEvent != EVENT_NONE)
                    extractObjects(roomEntry->pSecondSpriteLayer, roomEntry->secondSpriteset, &room->secondObjects, &room->secondObjectsCount);
            }
        }

        /* FIXME Extract sEventBasedConnections. */

        /* FIXME Extract sHatchLockEventsPointers. */

        data.backgroundsCount = TILED_LENGTHOF(backgrounds);
        data.backgrounds = calloc(data.backgroundsCount, sizeof(data.backgrounds[0]));
        for (int i = 0; i < data.backgroundsCount; i++)
        {
            data.backgrounds[i].id = i;
            data.backgrounds[i].name = strdup(backgrounds[i].name);
            data.backgrounds[i].tileLayer = tiledTileLayerNewFromLz77(backgrounds[i].data);
            data.backgrounds[i].tilesetId = tiledBackgroundFindTileset(backgrounds[i].data);
        }

        data.animatedPalettesCount = TILED_LENGTHOF(sAnimatedPaletteEntries);
        data.animatedPalettes = calloc(data.animatedPalettesCount, sizeof(data.animatedPalettes[0]));
        for (int i = 0; i < data.animatedPalettesCount; i++)
        {
            data.animatedPalettes[i].id = i;
            data.animatedPalettes[i].kind = (TiledPaletteAnimationKind)sAnimatedPaletteEntries[i].type;
            data.animatedPalettes[i].durationSeconds = ((double)sAnimatedPaletteEntries[i].framesPerState * (double)sAnimatedPaletteEntries[i].numbersOfStates) / (double)FRAMES_PER_SECOND;
            data.animatedPalettes[i].statesCount = sAnimatedPaletteEntries[i].numbersOfStates;
            /* FIXME Drop? */
            /* data.animatedPalettes[i].framesPerState = sAnimatedPaletteEntries[i].framesPerState; */
            data.animatedPalettes[i].palettePerState = sAnimatedPaletteEntries[i].pPalette;
        }

        data.animatedGraphicsCount = TILED_LENGTHOF(sAnimatedGraphicsEntries);
        data.animatedGraphics = calloc(data.animatedGraphicsCount, sizeof(data.animatedGraphics[0]));
        for (int i = 0; i < data.animatedGraphicsCount; i++)
        {
            data.animatedGraphics[i].id = i;
            data.animatedGraphics[i].kind = (TiledTileAnimationKind)sAnimatedGraphicsEntries[i].type;
            data.animatedGraphics[i].durationSeconds = ((double)sAnimatedGraphicsEntries[i].framesPerState * (double)sAnimatedGraphicsEntries[i].numberOfStates) / (double)FRAMES_PER_SECOND;
            data.animatedGraphics[i].statesCount = sAnimatedGraphicsEntries[i].numberOfStates;
            /* FIXME Drop? */
            /* data.animatedGraphics[i].framesPerState = sAnimatedGraphicsEntries[i].framesPerState; */
            data.animatedGraphics[i].graphicsPerState = sAnimatedGraphicsEntries[i].pGraphics;
        }

        assert(TILED_LENGTHOF(data.animatedTilesets[0].animatedGraphicsIds) == TILED_LENGTHOF(gAnimatedGraphicsData));
        data.animatedTilesetsCount = TILED_LENGTHOF(sAnimatedTilesetEntries);
        data.animatedTilesets = calloc(data.animatedTilesetsCount, sizeof(data.animatedTilesets[0]));
        for (int i = 0; i < data.animatedTilesetsCount; i++)
        {
            data.animatedTilesets[i].id = i;
            for (int j = 0; j < TILED_LENGTHOF(gAnimatedGraphicsData); j++)
            {
                /* There are 3 bytes for each animated tileset, but only the
                 * first one is used, the other two are always zero. */
                data.animatedTilesets[i].animatedGraphicsIds[j] = sAnimatedTilesetEntries[i][j * 3];
            }
        }
    }

    return &data;
}
