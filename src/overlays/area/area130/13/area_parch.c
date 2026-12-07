/* area130: code that recurs in other area overlays. */
#include "area130_13.h"
#include "menu/save_data.h"

#include "shared/Area_InitSpin.inc.c"

static void Area_ParchRingDraw(s16 x, s16 y, s16 radius_x, s16 radius_y);

/* func_801F31E8 */
MATCH static void Area_UpdateMode_801F31E8(void) {
    SYS_DISPATCH_BYTE(D_801F3ED8 + 0xC, SELF(Actor)->header.mode);
}

/* func_801F322C */
MATCH static void Area_ParchRingStart(void) {
    Actor* work;
    Actor* next;

    work           = SELF(Actor);
    work->sort_key = g_Actors[2].sort_key;
    work->timer    = 20;
    next           = SELF(Actor);
    next->vel.x    = 0;
    next->vel.y    = 0;
    next->screen_x = g_Actors[2].screen_x;
    next->screen_y = g_Actors[2].screen_y;
    next->header.mode++;
}

/* func_801F3284 */
MATCH static void Area_ParchRingGrow(void) {
    u16* cell;
    u8   timer;

    cell = &D_801469EA;
    *cell += 0xF00;
    SELF(Actor)->vel.x += 15;
    SELF(Actor)->vel.y += 10;
    Area_ParchRingDraw(SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->vel.x, SELF(Actor)->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode++;
    }
}

MATCH static void func_801F333C(void) {
    u16* cell;
    u8   timer;

    cell = &D_801469EA;
    *cell += 0xF00;
    Area_ParchRingDraw(SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->vel.x, SELF(Actor)->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F33CC */
MATCH static void Area_ParchRingEnd(void) {
    g_Actors[2].sort_key = SELF(Actor)->sort_key;
    Actor_Clear();
}

/* Draws a 32-wedge triangle fan around the screen point, alternating red and white with the frame
 * clock, and files it into the actor's cell. */
/* func_801F3400 */
MATCH static void Area_ParchRingDraw(s16 x, s16 y, s16 radius_x, s16 radius_y) {
    POLY_F3* prim;
    Vec2U16  point;
    u16      angle;
    u16      i;

    angle   = 0;
    point.x = FIXED_MUL(radius_x, rcos(angle));
    point.y = FIXED_MUL(radius_y, rsin(angle));
    i       = 0;
    do {
        prim = GFX_CURSOR(POLY_F3);
        SetPolyF3(prim);
        angle += 128;
        setXY2(prim, x, y, x + point.x, y + point.y);
        point.x  = FIXED_MUL(radius_x, rcos(angle));
        point.y  = FIXED_MUL(radius_y, rsin(angle));
        prim->x2 = x + point.x;
        prim->y2 = y + point.y;
        if (((g_FrameCount >> 2) & 1) != (i & 1)) {
            setRGB0(prim, 255, 0, 0);
        } else {
            setRGB0(prim, 255, 255, 255);
        }
        i += 1;
        Area_CellAddPrim(g_Actors[2].pos.x.fixed, g_Actors[2].pos.y.fixed, 12, sizeof(POLY_F3));
    } while (i < 32);
}

MATCH static void func_801F35B0(void) {
    g_UIMessageState.request = D_801F5058[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScenarioState.sub_step = 0xA;
            *g_ScriptVars            = 0;
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            g_ScenarioState.step = 6;
            break;
        case 1:
            *g_ScriptVars = 0;
            break;
    }
}

/* func_801F363C */
MATCH static void Area_ParchSpawnType4AtMember0(void) {
    Area_ClaimPartyActor(0, (D_801F3ED8 + 0x1Cu), 4);
}

/* func_801F36BC */
MATCH static void Area_ParchSpawnType3AtMember0(void) {
    Area_ClaimPartyActor(0, (D_801F3ED8 + 0x28u), 3);
}

/* func_801F373C */
MATCH static void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}

/* func_801F3760 */
MATCH static void Area_PlaySequence(void) {
    SND_SeqPlay(0, 1, 0x64, 0x64);
}

/* func_801F378C */
MATCH static void Area_FadeOutSequence(void) {
    SND_SeqFadeOut(0, 1, 4, 0x1E);
}

/* func_801F37B8 */
MATCH static void Area_PlayBGM(void) {
    SND_SeqPlay(0, 0, 0x64, 0x64);
    g_SaveData.snd_bgm_id = 0x83;
}

/* func_801F37F0 */
MATCH static void Area_ParchSpawnType3AtMember1(void) {
    Area_ClaimPartyActor(1, (D_801F3ED8 + 0x28u), 3);
}

/* func_801F3870 */
MATCH static void Area_ParchSpawnType3AtMember2(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET(&D_80146110);
    index     = D_80144F5C;
    y         = D_80146140;
    x         = D_8014613E;
    selection = D_801F3ED8[0x28u + index];
    result    = Actor_ClaimSlot(3, 0, selection, x, y);
    if ((u8)result != GAME_NONE) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F38F0 */
MATCH static void Area_ParchSpawnEffect78(void) {
    SpawnedActor* slot;
    Actor*        work;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x78;
        work               = SELF(Actor);
        WorldPos_Copy(&slot->pos, &work->pos);
    }
}

/* func_801F397C */
MATCH static void Area_ParchSpawnType1AtMember1(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET(&D_80145FD0);
    index     = D_80144F5B;
    y         = D_80146000;
    x         = D_80145FFE;
    selection = D_801F3ED8[0x28u + index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F39FC */
MATCH static void Area_ParchSpawnType1AtMember2(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET(&D_80146110);
    index     = D_80144F5C;
    y         = D_80146140;
    x         = D_8014613E;
    selection = D_801F3ED8[0x28u + index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F3A7C */
MATCH static void Area_ParchSpawnType4AtMember1(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET(&D_80145FD0);
    index     = D_80144F5B;
    y         = D_80146000;
    x         = D_80145FFE;
    selection = D_801F3ED8[0x34u + index];
    result    = Actor_ClaimSlot(4, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F3AFC */
MATCH static void Area_ParchSpawnType4AtMember2(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET(&D_80146110);
    index     = D_80144F5C;
    y         = D_80146140;
    x         = D_8014613E;
    selection = D_801F3ED8[0x34u + index];
    result    = Actor_ClaimSlot(4, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F3B7C */
MATCH static void Area_ParchSpawnType5AtMember1(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET(&D_80145FD0);
    index     = D_80144F5B;
    y         = D_80146000;
    x         = D_80145FFE;
    selection = D_801F3ED8[0x34u + index];
    result    = Actor_ClaimSlot(5, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F3BFC */
MATCH static void Area_ParchSpawnType5AtMember2(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET(&D_80146110);
    index     = D_80144F5C;
    y         = D_80146140;
    x         = D_8014613E;
    selection = D_801F3ED8[0x34u + index];
    result    = Actor_ClaimSlot(5, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F3C7C */
MATCH static void Area_GiveSeaCharts(void) {
    Item_VitalAdd(VITAL_ITEM_SEA_CHARTS);
}

/* func_801F3C9C */
MATCH static void Area_ParchStartEvent3F(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 0x3F;
    g_SaveData.scene_event.selection = 0;
}

/* func_801F3CD0 */
MATCH void Area_ParchGiveItemEvent(void) {
    u8* record;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
                break;
            }
            switch (g_SaveData.characters[CHAR_INDEX_WHELP].abilities.skill[0]) {
                case 0:
                    record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_AMMONIA);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ITEM, ITEM_AMMONIA, 1, 0);
                    break;
                case 1:
                    record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_WISDOM_SEED);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ITEM, ITEM_WISDOM_SEED, 1, 0);
                    break;
                case 2:
                    record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_WISDOM_FRUIT);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ITEM, ITEM_WISDOM_FRUIT, 1, 0);
                    break;
                case 3:
                    record = Item_GetRecord(ITEM_CATEGORY_ARMOR, ARMOR_LACQUER_ARMOR);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ARMOR, ARMOR_LACQUER_ARMOR, 1, 0);
                    break;
                case 4:
                    record = Item_GetRecord(ITEM_CATEGORY_WEAPON, WEAPON_BARBAROSSA);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_WEAPON, WEAPON_BARBAROSSA, 1, 0);
                    break;
                case 5:
                    record = Item_GetRecord(ITEM_CATEGORY_ACCESSORY, ACCESSORY_SHAMANS_RING);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_SHAMANS_RING, 1, 0);
                    break;
            }
            g_TextVariables[0][ITEM_NAME_LENGTH] = 0;
            g_TextVariables[1][8]                = 0;
            SCENARIO_MESSAGE_WAIT(MSG_AREA130_REWARD_THANKS, 1);
            break;
        case 1:
            if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x98);
            Game_ClearScriptActive();
            g_SaveData.scene_event.mode      = 0;
            g_SaveData.scene_event.selection = 0;
            break;
    }
}

u8 D_801F3ED8[12] = {96, 44, 31, 128, 220, 44, 31, 128, 16, 46, 31, 128};

u8 D_801F3EE4[12] = {44, 50, 31, 128, 132, 50, 31, 128, 60, 51, 31, 128};

u8 D_801F3EF0[40] = {204, 51, 31, 128, 0, 0, 40, 0, 44, 38, 18, 32, 32, 0, 0, 0, 0, 0, 44, 0, 40, 38, 18, 38, 38, 0, 0, 0, 0, 0, 44, 0, 40, 38, 18, 32, 34, 0, 0, 0};

u8 g_AreaExits[108] = {14, 32, 130, 0, 0,   11, 0, 141, 0, 2, 1, 0, 10, 142, 130, 0, 128, 14, 0,   33, 0, 3, 5, 0, 17, 12, 130, 0, 0, 41, 0,   89, 0, 2, 1, 0,
                       40, 90, 130, 0, 128, 17, 0, 13,  0, 3, 5, 0, 12, 20,  130, 0, 0,   12, 0,   84, 1, 2, 7, 0, 13, 83, 130, 0, 0, 13, 128, 20, 1, 3, 3, 0,
                       12, 51, 130, 0, 0,   50, 0, 111, 1, 2, 7, 0, 51, 110, 130, 0, 0,   13, 128, 51, 1, 3, 3, 0, 39, 32, 121, 0, 0, 31, 0,   66, 0, 2, 7, 0};

u8 g_AreaUnk2C[24] = {2, 126, 135, 2, 86, 44, 3, 0, 2, 87, 135, 2, 87, 10, 255, 0, 40, 114, 135, 2, 1, 128, 0, 0};

u8 g_AreaSetupStream[1344] = {
    244, 0,   246, 11,  244, 8,   246, 0,   17,  2,   15,  0,   3,   3,   0,   27,  0,   43,  3,   2,   1,   0,   0,   1,   19,  1,   230, 0,   1,   1,   0,   16,  0,   42,  6,   0,   0,   0,   0,
    2,   16,  2,   94,  0,   1,   1,   0,   17,  0,   41,  6,   0,   0,   8,   0,   3,   16,  1,   245, 0,   1,   1,   0,   32,  0,   34,  6,   0,   0,   72,  0,   4,   19,  2,   16,  0,   1,   1,
    0,   31,  0,   17,  6,   0,   0,   0,   128, 0,   23,  1,   230, 0,   1,   1,   0,   32,  0,   17,  6,   0,   0,   0,   128, 1,   23,  0,   5,   0,   3,   3,   0,   26,  0,   55,  3,   1,   1,
    0,   128, 2,   17,  0,   56,  0,   1,   1,   5,   14,  0,   17,  6,   0,   0,   8,   0,   8,   19,  0,   110, 0,   3,   3,   0,   16,  0,   44,  3,   2,   1,   0,   0,   9,   21,  0,   110, 0,
    3,   3,   0,   18,  0,   44,  3,   2,   1,   0,   0,   10,  23,  0,   87,  0,   1,   1,   0,   12,  0,   53,  6,   0,   0,   8,   255, 255, 21,  0,   87,  0,   3,   3,   0,   15,  0,   49,  3,
    2,   1,   0,   0,   11,  21,  1,   94,  0,   3,   3,   0,   37,  0,   37,  3,   3,   0,   0,   0,   12,  21,  1,   94,  0,   3,   3,   0,   38,  0,   38,  3,   3,   0,   0,   0,   12,  17,  1,
    94,  0,   3,   3,   0,   20,  0,   33,  3,   3,   0,   0,   0,   12,  17,  1,   94,  0,   3,   3,   0,   18,  0,   30,  3,   3,   0,   0,   0,   12,  16,  1,   190, 0,   8,   8,   0,   20,  0,
    51,  1,   2,   1,   8,   0,   13,  16,  1,   190, 0,   3,   3,   0,   25,  0,   58,  3,   2,   1,   8,   0,   13,  248, 246, 1,   16,  2,   95,  0,   1,   1,   5,   8,   0,   84,  6,   0,   0,
    72,  128, 3,   17,  1,   183, 0,   1,   1,   0,   9,   0,   81,  6,   0,   0,   64,  0,   15,  248, 246, 2,   241, 2,   9,   16,  1,   252, 0,   1,   1,   0,   39,  0,   84,  6,   0,   0,   88,
    128, 4,   253, 241, 2,   10,  0,   1,   252, 0,   1,   1,   0,   39,  0,   84,  4,   2,   0,   88,  128, 4,   4,   253, 241, 2,   11,  244, 6,   246, 0,   0,   1,   252, 0,   1,   1,   0,   39,
    0,   84,  4,   2,   0,   72,  0,   52,  5,   248, 246, 1,   0,   1,   252, 0,   1,   1,   0,   39,  0,   84,  4,   2,   0,   72,  255, 255, 6,   1,   2,   165, 0,   1,   1,   5,   42,  5,   84,
    4,   2,   0,   72,  255, 255, 8,   248, 246, 2,   0,   1,   252, 0,   1,   1,   0,   39,  0,   84,  4,   2,   0,   72,  255, 255, 7,   0,   2,   165, 0,   1,   1,   5,   42,  5,   84,  4,   2,
    0,   72,  255, 255, 9,   248, 245, 253, 241, 2,   12,  0,   1,   252, 0,   1,   1,   0,   39,  0,   84,  4,   2,   0,   72,  192, 8,   11,  253, 16,  1,   252, 0,   1,   1,   0,   39,  0,   84,
    6,   0,   0,   72,  192, 8,   254, 254, 254, 254, 241, 2,   5,   1,   2,   28,  0,   1,   1,   5,   41,  5,   80,  4,   2,   0,   72,  128, 5,   3,   253, 241, 2,   9,   16,  2,   28,  0,   1,
    1,   5,   41,  5,   80,  6,   0,   0,   72,  0,   36,  253, 241, 2,   11,  244, 6,   246, 0,   246, 1,   16,  2,   28,  0,   1,   1,   5,   41,  5,   80,  6,   0,   0,   72,  0,   39,  248, 246,
    2,   0,   2,   28,  0,   1,   1,   5,   41,  5,   80,  4,   2,   0,   72,  255, 255, 10,  248, 245, 253, 241, 2,   12,  0,   2,   28,  0,   1,   1,   5,   41,  0,   82,  4,   2,   0,   72,  0,
    72,  12,  253, 16,  2,   28,  0,   1,   1,   5,   41,  5,   80,  6,   0,   0,   72,  0,   72,  254, 254, 254, 254, 21,  0,   113, 0,   3,   3,   0,   36,  0,   87,  3,   2,   0,   64,  0,   18,
    19,  2,   6,   0,   3,   3,   0,   38,  0,   80,  3,   2,   1,   64,  128, 9,   248, 246, 4,   23,  2,   6,   0,   1,   1,   0,   41,  0,   107, 6,   0,   0,   64,  128, 6,   19,  2,   17,  0,
    3,   3,   0,   47,  0,   109, 3,   2,   1,   64,  128, 7,   23,  0,   87,  0,   1,   1,   5,   46,  5,   105, 6,   0,   0,   72,  0,   21,  248, 246, 5,   80,  1,   246, 1,   1,   5,   12,  0,
    134, 6,   0,   0,   88,  0,   22,  0,   1,   10,  83,  2,   207, 1,   1,   0,   3,   5,   138, 6,   0,   0,   64,  0,   23,  0,   0,   36,  83,  2,   207, 1,   1,   0,   3,   0,   133, 6,   0,
    0,   64,  0,   24,  0,   0,   35,  16,  0,   33,  0,   1,   1,   5,   4,   5,   126, 6,   0,   0,   88,  0,   25,  248, 245, 248, 246, 12,  246, 13,  246, 14,  246, 15,  246, 16,  246, 17,  244,
    8,   246, 0,   17,  2,   15,  0,   3,   3,   0,   27,  0,   43,  3,   2,   1,   0,   0,   1,   19,  1,   230, 0,   1,   1,   0,   16,  0,   42,  6,   0,   0,   0,   0,   2,   16,  2,   94,  0,
    1,   1,   0,   17,  0,   41,  6,   0,   0,   8,   0,   3,   16,  1,   245, 0,   1,   1,   0,   32,  0,   34,  6,   0,   0,   8,   0,   4,   19,  2,   16,  0,   1,   1,   0,   31,  0,   17,  6,
    0,   0,   0,   128, 0,   23,  1,   230, 0,   1,   1,   0,   32,  0,   17,  6,   0,   0,   0,   128, 1,   23,  0,   5,   0,   3,   3,   0,   26,  0,   55,  3,   1,   1,   0,   128, 2,   17,  0,
    56,  0,   1,   1,   5,   14,  0,   17,  6,   0,   0,   8,   0,   8,   19,  0,   110, 0,   3,   3,   0,   16,  0,   44,  3,   2,   1,   0,   0,   9,   21,  0,   110, 0,   3,   3,   0,   18,  0,
    44,  3,   2,   1,   0,   0,   10,  23,  0,   87,  0,   1,   1,   0,   12,  0,   53,  6,   0,   0,   8,   255, 255, 21,  0,   87,  0,   3,   3,   0,   15,  0,   49,  3,   2,   1,   0,   0,   11,
    21,  1,   94,  0,   3,   3,   0,   37,  0,   37,  3,   3,   0,   0,   0,   12,  21,  1,   94,  0,   3,   3,   0,   38,  0,   38,  3,   3,   0,   0,   0,   12,  17,  1,   94,  0,   3,   3,   0,
    20,  0,   33,  3,   3,   0,   0,   0,   12,  17,  1,   94,  0,   3,   3,   0,   18,  0,   30,  3,   3,   0,   0,   0,   12,  16,  1,   190, 0,   8,   8,   0,   20,  0,   51,  1,   2,   1,   8,
    0,   13,  16,  1,   190, 0,   3,   3,   0,   25,  0,   58,  3,   2,   1,   8,   0,   13,  248, 246, 1,   16,  2,   95,  0,   1,   1,   5,   8,   0,   84,  6,   0,   0,   72,  128, 3,   17,  1,
    183, 0,   1,   1,   0,   9,   0,   81,  6,   0,   0,   64,  0,   15,  248, 246, 2,   16,  1,   252, 0,   1,   1,   0,   39,  0,   84,  6,   0,   0,   72,  192, 8,   16,  2,   28,  0,   1,   1,
    5,   41,  5,   80,  6,   0,   0,   72,  0,   72,  21,  0,   113, 0,   3,   3,   0,   36,  0,   87,  3,   2,   0,   64,  0,   21,  19,  2,   6,   0,   3,   3,   0,   38,  0,   80,  3,   2,   1,
    64,  0,   78,  248, 246, 4,   23,  2,   6,   0,   1,   1,   0,   41,  0,   107, 6,   0,   0,   64,  128, 6,   19,  2,   17,  0,   3,   3,   0,   47,  0,   109, 3,   2,   1,   64,  128, 7,   23,
    0,   87,  0,   1,   1,   5,   46,  5,   105, 6,   0,   0,   72,  0,   21,  248, 246, 5,   80,  1,   246, 1,   1,   5,   12,  0,   134, 6,   0,   0,   88,  0,   22,  0,   1,   10,  83,  2,   207,
    1,   1,   0,   3,   5,   138, 6,   0,   0,   64,  0,   23,  0,   0,   36,  83,  2,   207, 1,   1,   0,   3,   0,   133, 6,   0,   0,   64,  0,   24,  0,   0,   35,  16,  0,   33,  0,   1,   1,
    5,   4,   5,   126, 6,   0,   0,   88,  0,   25,  248, 245, 248, 245, 255, 0,   0,   0};

u8 g_AreaScript0[4] = {255, 0, 0, 0};

u8 g_AreaScript1[8] = {244, 1, 192, 0, 255, 0, 0, 0};

u8 g_AreaScript2[8] = {244, 2, 96, 0, 255, 0, 0, 0};

u8 g_AreaScript3[16] = {161, 1, 146, 8, 26, 159, 227, 31, 162, 226, 0, 36, 255, 0, 0, 0};

u8 g_AreaScript4[32] = {161, 1, 227, 38, 146, 2, 40, 159, 162, 161, 3, 145, 2, 42, 159, 227, 40, 222, 2, 95, 162, 161, 5, 148, 2, 34, 159, 227, 41, 162, 255, 0};

u8 g_AreaScript5[16] = {161, 1, 147, 254, 38, 159, 227, 50, 162, 226, 0, 52, 255, 0, 0, 0};

u8 g_AreaScript6[12] = {161, 2, 147, 254, 38, 159, 226, 0, 52, 255, 0, 0};

u8 g_AreaScript7[20] = {161, 1, 145, 254, 40, 159, 95, 95, 227, 59, 162, 161, 4, 145, 0, 38, 159, 255, 0, 0};

u8 g_AreaScript8[12] = {244, 1, 160, 0, 161, 1, 14, 2, 0, 0, 253, 255};

u8 g_AreaScript9[12] = {244, 1, 160, 0, 161, 4, 14, 2, 0, 0, 253, 255};

u8 g_AreaScript10[72] = {161, 1, 145, 8,  30, 159, 161, 2, 14, 2, 0,   0,   253, 14, 3,  0, 1, 238, 60,  14, 5,   0,  0, 253, 227, 60,  95, 95, 162, 161, 5,   238, 14,  4, 0, 1,
                         222, 8, 95,  95, 95, 95,  14,  5, 0,  0, 253, 162, 161, 8,  14, 3, 0, 1,   238, 26, 238, 14, 6, 0,   0,   253, 14, 0,  0,   0,   253, 162, 255, 0, 0, 0};

u8 g_AreaScript11[4] = {255, 0, 0, 0};

u8 g_AreaScript12[28] = {161, 2, 14, 2, 0, 0, 253, 162, 161, 6, 14, 6, 0, 0, 253, 14, 0, 0, 0, 253, 162, 226, 0, 72, 255, 0, 0, 0};

u8* g_AreaScripts[13] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,  g_AreaScript4,  g_AreaScript5, g_AreaScript6,
                         g_AreaScript7, g_AreaScript8, g_AreaScript9, g_AreaScript10, g_AreaScript11, g_AreaScript12};

u8 g_AreaSetupChain0[24] = {241, 2, 4, 208, 0, 0, 5, 253, 241, 2, 12, 208, 0, 0, 26, 253, 208, 0, 0, 75, 254, 254, 255, 0};

u8 g_AreaSetupChain1[16] = {241, 2, 4, 208, 0, 0, 6, 253, 208, 0, 0, 27, 254, 255, 0, 0};

u8 g_AreaSetupChain2[24] = {241, 2, 4, 208, 0, 0, 7, 253, 241, 2, 12, 208, 0, 0, 28, 253, 208, 0, 0, 76, 254, 254, 255, 0};

u8 g_AreaSetupChain3[16] = {241, 2, 4, 208, 0, 0, 14, 253, 208, 0, 0, 29, 254, 255, 0, 0};

u8 g_AreaSetupChain4[28] = {241, 2, 4, 208, 0, 0, 16, 253, 241, 2, 9, 208, 0, 0, 30, 253, 208, 0, 255, 255, 208, 8, 128, 5, 254, 254, 255, 0};

u8 g_AreaSetupChain5[20] = {241, 2, 4, 208, 0, 0, 17, 253, 208, 0, 255, 255, 208, 8, 128, 1, 254, 255, 0, 0};

u8 g_AreaSetupChain6[16] = {241, 2, 4, 208, 0, 0, 19, 253, 208, 0, 0, 32, 254, 255, 0, 0};

u8 g_AreaSetupChain7[24] = {241, 2, 4, 208, 0, 0, 20, 253, 241, 2, 12, 208, 0, 0, 33, 253, 208, 0, 0, 77, 254, 254, 255, 0};

u8 g_AreaSetupChain8[20] = {241, 12, 152, 208, 0, 255, 255, 208, 8, 128, 65, 253, 208, 0, 0, 74, 254, 255, 0, 0};

u8 g_AreaSetupChain9[16] = {241, 2, 12, 208, 0, 0, 34, 253, 208, 0, 0, 78, 254, 255, 0, 0};

u8* g_AreaSetupLists[10] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2, g_AreaSetupChain3, g_AreaSetupChain4,
                            g_AreaSetupChain5, g_AreaSetupChain6, g_AreaSetupChain7, g_AreaSetupChain8, g_AreaSetupChain9};

u8 D_801F46F8[4] = {0, 0, 0, 0};

u8 g_AreaScript14_0[4] = {131, 0, 1, 1};

u8 g_AreaScript14_1[4] = {131, 2, 3, 3};

u8 g_AreaScript14_2[8] = {3, 7, 128, 128, 4, 5, 6, 0};

u8 g_AreaScript14_3[8] = {3, 7, 128, 128, 7, 8, 9, 0};

u8 g_AreaScript14_4[8] = {3, 7, 128, 128, 10, 11, 12, 0};

u8 g_AreaScript14_5[8] = {3, 7, 128, 128, 13, 14, 15, 0};

u8 g_AreaScript14_6[28] = {161, 2, 222, 0, 99, 84, 96, 82, 100, 84, 99, 84, 96, 82, 100, 84, 227, 35, 222, 1, 95, 227, 37, 160, 3, 161, 3, 239};

u8 g_AreaScript14_7[4] = {161, 3, 239, 0};

u8 g_AreaScript14_8[36] = {161, 2, 98, 84, 96, 82, 98, 84, 96, 82, 95, 162, 161, 4, 98, 84, 96, 82, 222, 3, 95, 95, 162, 161, 6, 98, 84, 96, 82, 160, 7, 161, 99, 239, 0, 0};

u8 g_AreaScript14_9[4] = {161, 99, 239, 0};

u8 g_AreaScript14_10[32] = {13, 41, 0, 84, 0, 40, 95, 95, 32, 24, 147, 0, 38, 159, 162, 161, 2, 16, 72, 222, 4, 227, 51, 222, 5, 160, 3, 161, 3, 239, 0, 0};

u8 g_AreaScript14_11[12] = {13, 40, 5, 86, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_12[12] = {13, 42, 0, 88, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_13[56] = {13, 41, 0, 84,  0,  40,  95, 95, 32, 24, 222, 4,  95, 95, 95, 95,  227, 55,  147, 0,   38, 159, 32, 40, 88,  227, 56,  14,
                            17, 0,  0, 253, 95, 162, 14, 85, 0,  0,  253, 14, 3,  0,  0,  253, 162, 161, 3,   228, 32, 24,  16, 72, 161, 6,   239, 0};

u8 g_AreaScript14_14[32] = {13, 40, 5, 86, 0, 24, 161, 2, 222, 6, 95, 95, 95, 95, 227, 57, 95, 162, 227, 58, 162, 227, 51, 217, 161, 5, 222, 5, 162, 161, 6, 239};

u8 g_AreaScript14_15[16] = {13, 42, 0, 88, 0, 24, 161, 2, 222, 7, 161, 6, 239, 0, 0, 0};

u8 g_AreaScript14_16[52] = {13,  41, 0,   84, 0,  40,  95, 95, 32, 24,  222, 4,   162, 161, 3,  14,  29,  0, 0,   84, 14, 1,   0,   0,  82,  162,
                            161, 6,  145, 0,  36, 159, 95, 95, 95, 227, 61,  162, 148, 0,   32, 159, 161, 9, 149, 0,  36, 159, 161, 99, 239, 0};

u8 g_AreaScript14_17[24] = {13, 40, 0, 86, 0, 24, 161, 4, 222, 9, 161, 7, 222, 11, 161, 9, 222, 13, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_18[40] = {13, 42, 0, 88, 0, 24, 161, 4, 222, 10, 95, 95, 95, 162, 161, 7, 222, 12, 95, 95, 95, 162, 161, 9, 222, 14, 95, 95, 95, 227, 63, 95, 95, 162, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_19[112] = {13, 41, 0,  83, 0,   24, 95,  95,  14, 29, 0,   0,   84, 14,  1, 0,  0,   82,  14,  29, 0,   0,  84,  14, 1,   0, 0,  82,  227, 65,  14,  29,  0,   0, 84, 14, 1, 0,
                             0,  82, 95, 95, 227, 66, 162, 148, 0,  32, 159, 161, 3,  145, 0, 36, 159, 162, 227, 68, 222, 15, 227, 69, 146, 0, 36, 159, 88,  227, 70,  162, 161, 7, 14, 29, 0, 0,
                             84, 14, 1,  0,  0,   82, 14,  29,  0,  0,  84,  14,  1,  0,   0, 82, 227, 71,  14,  29, 0,   0,  84,  14, 1,   0, 0,  82,  160, 10,  161, 10,  239, 0, 0,  0};

u8 g_AreaScript14_20[20] = {13, 40, 0, 86, 0, 24, 161, 1, 222, 11, 161, 5, 222, 9, 161, 10, 239, 0, 0, 0};

u8 g_AreaScript14_21[28] = {13, 40, 0, 88, 0, 24, 161, 1, 222, 12, 95, 95, 95, 227, 67, 162, 161, 5, 222, 10, 95, 95, 95, 162, 161, 10, 239, 0};

u8* g_AreaScripts14[22] = {g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,
                           g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15,
                           g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21};

u8 g_AreaCameraScript0[4] = {239, 0, 0, 0};

u8* g_AreaCameraScripts[1] = {g_AreaCameraScript0};

u8 g_AreaDefTarget0[760] = {
    3, 0, 80,  0,   176, 255, 208, 255, 176, 255, 176, 255, 208, 255, 80,  0,   192, 255, 0,   0,   176, 255, 192, 255, 0,   0,   0,   0,   154, 240, 89,  4,   200, 136, 231, 136, 200, 147, 231, 147,
    3, 0, 176, 255, 64,  0,   208, 255, 80,  0,   64,  0,   208, 255, 176, 255, 48,  0,   0,   0,   80,  0,   48,  0,   0,   0,   0,   0,   102, 15,  89,  4,   231, 171, 200, 171, 231, 160, 200, 160,
    3, 0, 128, 0,   48,  0,   240, 255, 144, 0,   48,  0,   208, 255, 128, 0,   208, 255, 240, 255, 144, 0,   192, 255, 208, 255, 54,  15,  0,   0,   246, 4,   187, 163, 176, 163, 187, 140, 176, 140,
    3, 0, 128, 255, 48,  0,   240, 255, 128, 255, 208, 255, 240, 255, 112, 255, 48,  0,   208, 255, 112, 255, 192, 255, 208, 255, 202, 240, 0,   0,   246, 4,   244, 163, 244, 140, 255, 163, 255, 140,
    3, 0, 112, 255, 192, 255, 208, 255, 128, 255, 208, 255, 240, 255, 176, 255, 176, 255, 208, 255, 176, 255, 192, 255, 0,   0,   103, 250, 170, 242, 216, 6,   243, 136, 243, 147, 232, 136, 232, 147,
    3, 0, 144, 0,   192, 255, 208, 255, 80,  0,   176, 255, 208, 255, 128, 0,   208, 255, 240, 255, 80,  0,   192, 255, 0,   0,   120, 3,   248, 240, 62,  4,   188, 136, 199, 136, 188, 147, 199, 147,
    3, 0, 112, 255, 48,  0,   208, 255, 176, 255, 64,  0,   208, 255, 128, 255, 48,  0,   240, 255, 176, 255, 48,  0,   0,   0,   136, 252, 8,   15,  62,  4,   243, 171, 232, 171, 243, 160, 232, 160,
    3, 0, 144, 0,   48,  0,   208, 255, 128, 0,   48,  0,   240, 255, 80,  0,   64,  0,   208, 255, 80,  0,   48,  0,   0,   0,   153, 5,   86,  13,  216, 6,   188, 171, 188, 160, 199, 171, 199, 160,
    3, 0, 176, 255, 48,  0,   160, 255, 176, 255, 192, 255, 160, 255, 80,  0,   48,  0,   160, 255, 80,  0,   192, 255, 160, 255, 0,   0,   0,   0,   0,   240, 231, 96,  231, 119, 200, 96,  200, 119,
    3, 0, 176, 255, 48,  0,   160, 255, 128, 255, 48,  0,   176, 255, 176, 255, 192, 255, 160, 255, 128, 255, 208, 255, 176, 255, 10,  252, 0,   0,   128, 240, 232, 96,  243, 96,  232, 119, 243, 119,
    3, 0, 80,  0,   48,  0,   160, 255, 80,  0,   192, 255, 160, 255, 128, 0,   48,  0,   176, 255, 128, 0,   208, 255, 176, 255, 246, 3,   0,   0,   128, 240, 199, 96,  199, 119, 188, 96,  188, 119,
    3, 0, 80,  0,   48,  0,   160, 255, 128, 0,   48,  0,   176, 255, 80,  0,   64,  0,   208, 255, 144, 0,   48,  0,   208, 255, 153, 5,   86,  13,  40,  249, 199, 95,  188, 95,  199, 84,  188, 84,
    3, 0, 176, 255, 48,  0,   160, 255, 176, 255, 64,  0,   208, 255, 128, 255, 48,  0,   176, 255, 112, 255, 48,  0,   208, 255, 136, 252, 8,   15,  194, 251, 232, 95,  232, 84,  243, 95,  243, 84,
    3, 0, 128, 0,   48,  0,   176, 255, 128, 0,   208, 255, 176, 255, 144, 0,   48,  0,   208, 255, 144, 0,   192, 255, 208, 255, 54,  15,  0,   0,   10,  251, 187, 96,  187, 119, 176, 96,  176, 119,
    3, 0, 128, 255, 48,  0,   176, 255, 112, 255, 48,  0,   208, 255, 128, 255, 208, 255, 176, 255, 112, 255, 192, 255, 208, 255, 202, 240, 0,   0,   10,  251, 244, 96,  255, 96,  244, 119, 255, 119,
    3, 0, 80,  0,   192, 255, 160, 255, 80,  0,   176, 255, 208, 255, 128, 0,   208, 255, 176, 255, 144, 0,   192, 255, 208, 255, 120, 3,   248, 240, 194, 251, 199, 120, 199, 131, 188, 122, 188, 131,
    3, 0, 176, 255, 192, 255, 160, 255, 128, 255, 208, 255, 176, 255, 176, 255, 176, 255, 208, 255, 112, 255, 192, 255, 208, 255, 103, 250, 170, 242, 40,  249, 232, 120, 243, 120, 232, 131, 243, 131,
    3, 0, 176, 255, 48,  0,   160, 255, 80,  0,   48,  0,   160, 255, 176, 255, 64,  0,   208, 255, 80,  0,   64,  0,   208, 255, 0,   0,   102, 15,  167, 251, 231, 95,  200, 95,  231, 84,  200, 84,
    3, 0, 80,  0,   192, 255, 160, 255, 176, 255, 192, 255, 160, 255, 80,  0,   176, 255, 208, 255, 176, 255, 176, 255, 208, 255, 0,   0,   154, 240, 167, 251, 200, 120, 231, 120, 200, 131, 231, 131};

u8 g_AreaDefTarget1[840] = {
    4, 0, 144, 0,   144, 255, 0,   0,   144, 0,   144, 255, 224, 255, 96,  0,   144, 255, 240, 255, 96,  0,   144, 255, 224, 255, 0,   0,   0,   240, 0,   0,   107, 140, 102, 140, 104, 129, 100, 129,
    4, 0, 144, 0,   144, 255, 0,   0,   144, 0,   208, 255, 240, 255, 144, 0,   144, 255, 224, 255, 144, 0,   208, 255, 208, 255, 0,   16,  0,   0,   0,   0,   166, 155, 152, 152, 166, 150, 152, 144,
    4, 0, 144, 0,   208, 255, 240, 255, 144, 0,   48,  0,   240, 255, 144, 0,   208, 255, 208, 255, 144, 0,   48,  0,   208, 255, 0,   16,  0,   0,   0,   0,   152, 152, 132, 152, 152, 144, 132, 144,
    4, 0, 144, 0,   112, 0,   0,   0,   144, 0,   112, 0,   224, 255, 144, 0,   48,  0,   240, 255, 144, 0,   48,  0,   208, 255, 0,   16,  0,   0,   0,   0,   121, 155, 121, 150, 132, 152, 132, 144,
    4, 0, 144, 0,   112, 0,   0,   0,   96,  0,   112, 0,   240, 255, 144, 0,   112, 0,   224, 255, 96,  0,   112, 0,   224, 255, 0,   0,   0,   16,  0,   0,   110, 141, 113, 130, 115, 141, 117, 130,
    4, 0, 224, 255, 160, 255, 240, 255, 224, 255, 160, 255, 224, 255, 128, 255, 176, 255, 240, 255, 128, 255, 176, 255, 224, 255, 183, 253, 42,  240, 0,   0,   104, 104, 100, 104, 104, 86,  100, 86,
    4, 0, 128, 255, 176, 255, 240, 255, 128, 255, 176, 255, 224, 255, 96,  255, 208, 255, 224, 255, 96,  255, 208, 255, 208, 255, 37,  242, 255, 247, 0,   0,   121, 168, 121, 163, 130, 165, 130, 160,
    4, 0, 96,  255, 208, 255, 224, 255, 96,  255, 208, 255, 208, 255, 96,  255, 48,  0,   224, 255, 96,  255, 48,  0,   208, 255, 31,  240, 9,   254, 0,   0,   130, 165, 130, 160, 151, 165, 151, 160,
    4, 0, 96,  255, 112, 0,   0,   0,   96,  255, 48,  0,   224, 255, 96,  255, 112, 0,   224, 255, 96,  255, 48,  0,   208, 255, 0,   240, 0,   0,   0,   0,   162, 171, 151, 165, 162, 165, 151, 160,
    4, 0, 96,  255, 112, 0,   0,   0,   96,  255, 112, 0,   224, 255, 224, 255, 112, 0,   240, 255, 224, 255, 112, 0,   224, 255, 0,   0,   0,   16,  0,   0,   110, 81,  115, 81,  113, 106, 117, 106,
    4, 0, 144, 0,   144, 255, 224, 255, 144, 0,   208, 255, 208, 255, 96,  0,   144, 255, 224, 255, 96,  0,   208, 255, 192, 255, 7,   3,   193, 250, 49,  241, 167, 140, 153, 140, 167, 128, 153, 128,
    4, 0, 96,  0,   144, 255, 240, 255, 96,  0,   144, 255, 224, 255, 224, 255, 160, 255, 240, 255, 224, 255, 160, 255, 224, 255, 85,  254, 22,  240, 0,   0,   104, 129, 100, 129, 104, 104, 100, 104,
    4, 0, 96,  255, 208, 255, 208, 255, 128, 255, 176, 255, 224, 255, 224, 255, 208, 255, 192, 255, 224, 255, 160, 255, 224, 255, 75,  255, 25,  251, 201, 240, 153, 83,  161, 87,  153, 104, 163, 104,
    4, 0, 144, 0,   112, 0,   224, 255, 96,  0,   112, 0,   224, 255, 144, 0,   48,  0,   208, 255, 96,  0,   48,  0,   192, 255, 241, 2,   94,  6,   159, 241, 121, 140, 121, 128, 132, 140, 132, 128,
    4, 0, 96,  0,   112, 0,   240, 255, 224, 255, 112, 0,   240, 255, 96,  0,   112, 0,   224, 255, 224, 255, 112, 0,   224, 255, 0,   0,   0,   16,  0,   0,   113, 130, 113, 106, 117, 130, 117, 106,
    4, 0, 96,  255, 112, 0,   224, 255, 96,  255, 48,  0,   208, 255, 224, 255, 112, 0,   224, 255, 224, 255, 48,  0,   192, 255, 165, 254, 117, 6,   108, 241, 121, 81,  132, 81,  121, 104, 132, 104,
    4, 0, 224, 255, 112, 0,   224, 255, 224, 255, 48,  0,   192, 255, 96,  0,   112, 0,   224, 255, 96,  0,   48,  0,   192, 255, 0,   0,   123, 6,   95,  241, 121, 104, 132, 104, 121, 128, 132, 128,
    4, 0, 144, 0,   48,  0,   208, 255, 96,  0,   48,  0,   192, 255, 144, 0,   208, 255, 208, 255, 96,  0,   208, 255, 192, 255, 53,  3,   0,   0,   83,  240, 132, 140, 132, 128, 153, 140, 153, 128,
    4, 0, 96,  0,   144, 255, 224, 255, 96,  0,   208, 255, 192, 255, 224, 255, 160, 255, 224, 255, 224, 255, 208, 255, 192, 255, 0,   0,   168, 250, 235, 240, 167, 128, 153, 128, 163, 104, 153, 104,
    4, 0, 96,  255, 48,  0,   208, 255, 96,  255, 208, 255, 208, 255, 224, 255, 48,  0,   192, 255, 224, 255, 208, 255, 192, 255, 95,  254, 204, 255, 22,  240, 132, 81,  153, 83,  132, 104, 153, 104,
    4, 0, 96,  0,   208, 255, 192, 255, 96,  0,   48,  0,   192, 255, 224, 255, 208, 255, 192, 255, 224, 255, 48,  0,   192, 255, 0,   0,   0,   0,   0,   240, 153, 128, 132, 128, 153, 104, 132, 104};

AreaDefRow g_AreaDefRows[2] = {{{19, 0, 0, 0}, g_AreaDefTarget0}, {{21, 1, 0, 16}, g_AreaDefTarget1}};

Callback g_AreaAreaScripts[16] = {Area_ParchSpawnType4AtMember0,
                                  Area_ParchSpawnType3AtMember0,
                                  Area_StopSequence,
                                  Area_PlaySequence,
                                  Area_FadeOutSequence,
                                  Area_PlayBGM,
                                  Area_ParchSpawnType3AtMember1,
                                  Area_ParchSpawnType3AtMember2,
                                  Area_ParchSpawnEffect78,
                                  Area_ParchSpawnType1AtMember1,
                                  Area_ParchSpawnType1AtMember2,
                                  Area_ParchSpawnType4AtMember1,
                                  Area_ParchSpawnType4AtMember2,
                                  Area_ParchSpawnType5AtMember1,
                                  Area_ParchSpawnType5AtMember2,
                                  Area_GiveSeaCharts};

Callback g_AreaSteps[1] = {func_801F35B0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[6],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       8,
                       2,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

u16 D_801F5058[2] = {53, 54};
