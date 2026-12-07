/* area130: code that recurs in other area overlays. */
#include "area130_13.h"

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
    g_UIMessageRequest = D_801F5058[g_UIMessageChoice];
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
    g_SndBGMId = 0x83;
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
    g_SceneEventState.mode      = 0x3F;
    g_SceneEventState.selection = 0;
}

/* func_801F3CD0 */
MATCH void Area_ParchGiveItemEvent(void) {
    u8* record;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
                break;
            }
            switch (g_Characters[CHAR_INDEX_WHELP].abilities.skill[0]) {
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
            SYS_SetFlag(g_SceneEventFlags, 0x98);
            Game_ClearScriptActive();
            g_SceneEventState.mode      = 0;
            g_SceneEventState.selection = 0;
            break;
    }
}
