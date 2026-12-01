/* The inn steps after the save: the wait for the message and the answer, closing the inn and the camp rest. */
#include "shop_00.h"
#include "area/map.h"

/* func_801D5E88 */
MATCH void Menu_SaveWaitMessage(void) {
    volatile u8* p;
    u8           val;

    switch (D_801E60EC) {
        case SAVE_WAIT_PROBE:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x9C);
            break;
        default:
        case SAVE_WAIT_OVERWRITE:
        case SAVE_WAIT_CREATE:
        case 24:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, D_801E60EC + 0x85);
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
            break;
        case SAVE_WAIT_FORMAT:
        case SAVE_WAIT_SCAN:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, D_801E60EC + 0x85);
            SAVE_DrawPortTabs(98, 76, D_801E60F8, g_SaveCardPort, 1);
            break;
    }
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    p   = &D_80148654;
    val = *p - 1;
    *p  = val;
    if (val == 0) {
        g_MenuStep.state = D_801E6094;
    }
}

/* func_801D6018 */
MATCH void Menu_SaveWaitAnswer(void) {
    u8 count;

    MENU_DRAW_HEADER();
    if (g_UIWindowChannel & FRONTEND_FLAG_CONFIRM) {
        if (D_8014865B == 0) {
            count      = D_80148651;
            D_80148654 = 0;
            D_80148651 = count + 1;
        } else {
            D_80148651 = 3;
            D_80148652 = 0;
        }
    }
}

/* func_801D60B0 */
MATCH void Menu_InnClose(void) {
    u8* counter;
    u8  cursor;
    u8  count;

    counter = &D_80148654;
    cursor  = *counter;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x12 - cursor * 20) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    count = *counter;
    count++;
    *counter = count;
    if (count == 5) {
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        if (g_GameRequestFlags == AREA_LOAD_FLAG_SHOP || g_GameAreaId == AREA_ID_BLACK_SHIP || g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP || g_GameAreaId == AREA_ID_DESERT_ENTRANCE_CAMP) {
            D_8014865C = D_8014865F;
        }
    }
}

/* func_801D6184 */
MATCH void Shop_RunCampRest(void) {
    SYS_DISPATCH_BYTE(g_ShopCampRestStepHandlers, g_MenuStep.sub_step);
}

/* File-local declarations: frontend flag word, party-size byte, party pointer table, and helpers owned by this target or the executable overlay. */

/* func_801D61C0 */
MATCH void Shop_CampRestPauseMusic(void) {
    s16 value;
    s16 i;
    s16 next;

    if (SYS_TestFlag(g_SceneEventFlags, 119) != 0) {
        g_MenuStep.sub_step = 6;
        UI_MessageStartArea(MSG_AREA175_PICK_NICKNAME_TARGET);
        return;
    }
    if (g_ScenarioState.scenario_id != 0xE || SYS_TestFlag(*g_SceneFlags, 5) == 0) {
        SYS_SetFlag(g_SceneEventFlags, 119);
    }
    i = 0;
    do {
        value         = SsIsEos(0, i);
        D_801E6100[i] = value;
        if (value != 0) {
            SsSepPause(0, i);
            /* FAKE: the order fence keeps the next-value increment in the cue call's delay slot. */
            FAKE_ORDER_FENCE();
        }
        next = i + 1;
        i    = next;
    } while (next < 4);
    UI_ModeSet(UI_MODE_FADE_OUT);
    {
        u8* state;

        state = &g_MenuStep.sub_step;
        *state += 1;
    }
}

/* UI-owner row field behind the scratchpad row pointer. */
#define SPAD_ROW(type, offset) FIELD(type, g_Self, offset)

/* func_801D62DC */
MATCH void Shop_CampRestRestoreArea(void) {
    s32 offset;
    s32 base;
    u8  selection;
    u8  i;
    u8  track;
    u8* selection_ptr;

    if (WINDOW_EFFECT_BUSY()) {
        return;
    }
    Shop_ClearScreenTile();
    if (g_GameAreaId == AREA_ID_ADULT_CAMP || g_GameAreaId == AREA_ID_DESERT_ENTRANCE_CAMP ||
        (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST && g_ScenarioState.scenario_id == 0xE && SYS_TestFlag(g_SceneFlags[0], 5) != 0)) {
        for (track = 0; track < 4; track++) {
            if (D_801E6100[track] != 0) {
                SsSepReplay(0, track);
            }
        }
    } else {
        selection_ptr  = &g_SndBGMId;
        *selection_ptr = 0xFF;
        selection      = 0;
        if (g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
            SYS_ClearFlag(selection_ptr - 0x101, 119);
            selection = 1;
        }
        if (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST) {
            selection = 2;
        }
        g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
        g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        i = 0;
        if (g_Game.party_size != 0) {
            base = selection * 0x30;
            do {
                SELF_SET(((u8*)g_Game.members + i * BATTLE_PARTY_STRIDE));
                Party_MemberLoadSprite(g_Game.members[i].chr.character_id, i);
                Script_Select(SELF(Actor)->direction);
                offset                      = i * 0x10 + base;
                SELF(ShopSelection)->unk_34 = FIELD(s32, &D_801E537C, offset);
                SELF(ShopSelection)->unk_38 = FIELD(s32, &D_801E5380, offset);
                SELF(ShopSelection)->unk_3C = FIELD(s32, &D_801E5384, offset);
                SPAD_ROW(u8, 0x1u)          = 0;
                SPAD_ROW(u8, 0x2u)          = 0;
                SPAD_ROW(u8, 0x3u)          = 0;
                SPAD_ROW(u8, 0x4u)          = 0;
                i++;
            } while (i < g_PartySize);
        }
        g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
        g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
        Area_InitMapRenderer();
        Area_RunSetupStream(*g_AreaLoads[g_GameAreaId]);
    }
    (LOB(g_MenuStep.sub_step))++;
}

/* func_801D65A0 */
MATCH void Shop_CampRestPlayJingle(void) {
    u8 count;

    Shop_ClearScreenTile();
    SND_XAStartStream(0, 1);
    count      = D_80148651;
    D_80148654 = 0x96;
    D_80148651 = count + 1;
}

/* func_801D65EC */
MATCH void Shop_CampRestWaitJingle(void) {
    ETC_ADVANCE_CUE_AFTER_COUNTDOWN(D_80148651);
}

/* func_801D6668 */
MATCH void Shop_CampRestWaitFade(void) {
    volatile u8* state;

    if (WINDOW_EFFECT_IDLE()) {
        Shop_RestoreParty(0);
        state = &g_MenuStep.sub_step;
        *state += 1;
    }
}

/* func_801D66AC */
MATCH void Shop_CampRestDone(void) {
    g_MenuStep.step     = 1;
    g_MenuStep.sub_step = 0;
}

/* func_801D66C8 */
MATCH void Shop_CampRestWaitMessage(void) {
    if (g_UIWindowChannel & FRONTEND_FLAG_CONFIRM) {
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
    }
}

Callback g_MenuScreenStepHandlers[MENU_SCREEN_COUNT] = {
    Menu_SelectScreen, Menu_ScreenStep1, Shop_RunScreen, Menu_RunInn, Menu_ScreenStep1, Menu_RunInoculation, Menu_RunPartySwap, Menu_RunSkillInk, Master_PickQuitter, Shop_RunStep9, Shop_RunCampRest,
};

Callback g_ShopScreenStepHandlers[SHOP_STEP2_COUNT] = {
    Shop_RunOpen, Shop_RunCommandChoice, Shop_RunBuy, Shop_RunSell, Shop_WaitClose,
};

Callback g_ShopOpenStepHandlers[SHOP_STEP2_SUB0_COUNT] = {
    Shop_OpenSlideIn,
    Shop_OpenWait,
};

Callback g_ShopCommandChoiceStepHandlers[SHOP_STEP2_SUB1_COUNT] = {
    func_801D12FC,
};

Callback g_ShopBuyStepHandlers[SHOP_STEP2_SUB2_COUNT] = {
    Shop_BuyOpen, Shop_BuyChooseItem, Shop_BuyChooseCount, Shop_BuyConfirm, Shop_BuyAskEquip, Shop_BuyChooseMember, Shop_BuyEquip, Shop_BuyEquipMessage,
};

Callback g_ShopSellStepHandlers[SHOP_STEP2_SUB3_COUNT] = {
    Shop_SellOpen, Shop_SellChooseItem, Shop_SellChooseCount, Shop_SellConfirm, Shop_SellEnd,
};

Callback g_ShopSellOnlyStepHandlers[SHOP_STEP8_COUNT] = {
    Shop_SellOnlyOpen,
    Shop_SellOnlySlideIn,
    Shop_RunSellOnlySell,
    Shop_SellOnlyClose,
};

/* clang-format off */
Callback g_ShopSellOnlySellStepHandlers[SHOP_STEP8_SUB2_COUNT] = {
    Shop_SellOpen,
    Shop_SellChooseItem,
    Shop_SellChooseCount,
    Shop_SellConfirm,
    Shop_SellEnd,
};

u8 D_801E51E8[0xDC] = {
    0x00, 0x00, 0x00, 0x03, 0x00, 0x01, 0x04, 0x00, 0x01, 0x05, 0x00, 0x01,
    0x06, 0x00, 0x01, 0x07, 0x00, 0x01, 0x08, 0x00, 0x01, 0x09, 0x00, 0x01,
    0x00, 0x02, 0x14, 0x06, 0x02, 0x15, 0x07, 0x02, 0x15, 0x08, 0x02, 0x15,
    0x09, 0x02, 0x15, 0x0A, 0x00, 0x08, 0x0B, 0x00, 0x09, 0x0C, 0x00, 0x0D,
    0x0D, 0x00, 0x0D, 0x0E, 0x00, 0x0D, 0x0F, 0x00, 0x0F, 0x0B, 0x01, 0x0A,
    0x0F, 0x01, 0x10, 0x0B, 0x02, 0x0A, 0x0F, 0x02, 0x10, 0x0B, 0x03, 0x0A,
    0x0F, 0x03, 0x10, 0x0B, 0x04, 0x0A, 0x0F, 0x04, 0x10, 0x0B, 0x05, 0x0B,
    0x0B, 0x06, 0x0C, 0x0C, 0x05, 0x0E, 0x0D, 0x05, 0x0E, 0x0E, 0x05, 0x0E,
    0x0F, 0x05, 0x11, 0x10, 0x00, 0x09, 0x11, 0x00, 0x0D, 0x12, 0x00, 0x0D,
    0x13, 0x00, 0x0D, 0x14, 0x00, 0x0F, 0x10, 0x01, 0x0A, 0x14, 0x01, 0x10,
    0x10, 0x02, 0x0A, 0x14, 0x02, 0x10, 0x10, 0x03, 0x0A, 0x14, 0x03, 0x10,
    0x10, 0x04, 0x0A, 0x14, 0x04, 0x10, 0x10, 0x05, 0x0B, 0x10, 0x06, 0x0C,
    0x11, 0x05, 0x0E, 0x12, 0x05, 0x0E, 0x13, 0x05, 0x0E, 0x14, 0x05, 0x11,
    0x15, 0x00, 0x09, 0x16, 0x00, 0x0D, 0x17, 0x00, 0x0D, 0x18, 0x00, 0x0D,
    0x19, 0x00, 0x12, 0x15, 0x01, 0x0A, 0x19, 0x01, 0x10, 0x15, 0x02, 0x0A,
    0x19, 0x02, 0x10, 0x15, 0x03, 0x0A, 0x19, 0x03, 0x10, 0x15, 0x04, 0x0A,
    0x19, 0x04, 0x10, 0x15, 0x05, 0x0B, 0x15, 0x06, 0x0C, 0x16, 0x05, 0x0E,
    0x17, 0x05, 0x0E, 0x18, 0x05, 0x0E, 0x19, 0x05, 0x13, 0x19, 0x05, 0x13,
    0x00, 0x00, 0xFF, 0x00,
};

Callback g_InnStepHandlers[INN_STEP_COUNT] = {
    Menu_InnOpen, Menu_RunInnMenu, Menu_RunInnRest, SAVE_DispatchState, Menu_InnClose,
};

Callback g_InnMenuStepHandlers[INN_MENU_STATE_COUNT] = {
    Menu_InnMenuHeaderIn, Menu_InnMenuAskStay, Menu_InnMenuChoiceIn, Menu_InnMenuChooseStay, Menu_InnMenuNoMoney, Menu_InnMenuChoiceOut,
};

Callback g_InnRestStepHandlers[INN_REST_STATE_COUNT] = {
    Menu_InnRestFadeOut, Menu_InnRestWaitFade, Menu_InnRestPlayJingle, Menu_InnRestWaitJingle, Menu_InnRestAskSave, Menu_InnRestWaitSaveAnswer, Menu_InnRestEnd,
};

Callback g_SaveStepHandlers[SAVE_STATE_COUNT] = {
    Menu_SaveBegin,      Menu_SaveWaitProbe,  Menu_SaveProbeCards,       Menu_SavePortTabsIn,    Menu_SaveChoosePort, Menu_SaveScanPort,     Menu_SavePortTabsOut,
    Menu_SaveSlotsIn,    Menu_SaveChooseSlot, Menu_SaveConfirmOverwrite, Menu_SaveOverwriteSlot, Menu_SaveSlotsOut,   Menu_SaveReportResult, Menu_SaveConfirmCreate,
    Menu_SaveCreateSlot, Menu_SaveAskFormat,  Menu_SaveConfirmFormat,    Menu_SaveFormatCard,    Menu_SaveAskNext,    Menu_SaveWaitMessage,  Menu_SaveWaitAnswer,
};

Callback g_ShopCampRestStepHandlers[SHOP_STEP10_COUNT] = {
    Shop_CampRestPauseMusic, Shop_CampRestRestoreArea, Shop_CampRestPlayJingle, Shop_CampRestWaitJingle, Shop_CampRestWaitFade, Shop_CampRestDone, Shop_CampRestWaitMessage,
};

s32 D_801E537C[1] = {0x003D0000};
s32 D_801E5380[1] = {0x000E0000};

s32 D_801E5384[] = {
    0x01000000, 0x00000000, 0x003E0000, 0x000C0000, 0x01000000, 0x00000000, 0x003C0000, 0x000C0000, 0x01000000, 0x00000000, 0x00328000, 0x002C0000,
    0x01800000, 0x00000000, 0x00348000, 0x002B0000, 0x01800000, 0x00000000, 0x00348000, 0x002D0000, 0x01800000, 0x00000000, 0x00480000, 0x000E0000,
    0x01000000, 0x00000000, 0x00490000, 0x000C0000, 0x01000000, 0x00000000, 0x00470000, 0x000C0000, 0x01000000, 0x00000000,
};

static char D_801E540C[4] = "\x82\x4F";

static char D_801E5410[4] = "\x82\x50";

static char D_801E5414[4] = "\x82\x51";

static char D_801E5418[4] = "\x82\x52";

static char D_801E541C[4] = "\x82\x53";

static char D_801E5420[4] = "\x82\x54";

static char D_801E5424[4] = "\x82\x55";

static char D_801E5428[4] = "\x82\x56";

static char D_801E542C[4] = "\x82\x57";

static char D_801E5430[4] = "\x82\x58";

const char* D_801E5434[10] = {
    D_801E540C, D_801E5410, D_801E5414, D_801E5418, D_801E541C, D_801E5420, D_801E5424, D_801E5428, D_801E542C, D_801E5430,
};

Callback g_InoculationStepHandlers[INOCULATION_STEP_COUNT] = {
    Menu_InoculationSlideIn,  Menu_InoculationChooseMember, Menu_InoculationChooseType,  Menu_InoculationConfirm,
    Menu_InoculationSlideOut, Menu_InoculationDoneMessage,  Menu_InoculationQuitMessage, Menu_InoculationRefuseMessage,
};

SpriteRunPart g_MenuCharacterFrameSprites[47] = {
    {0, 0, 0},
    {0, 2, 2},
    {3, 0, 1},
    {3, 2, 3},
    {3, 5, 4},
    {4, 0, 1},
    {4, 2, 3},
    {4, 5, 4},
    {5, 0, 1},
    {5, 2, 3},
    {5, 5, 4},
    {6, 0, 1},
    {6, 2, 3},
    {6, 5, 4},
    {7, 0, 1},
    {7, 2, 3},
    {7, 5, 4},
    {8, 0, 1},
    {8, 2, 3},
    {8, 5, 4},
    {9, 0, 1},
    {9, 2, 5},
    {9, 3, 6},
    {9, 4, 6},
    {9, 5, 7},
    {10, 0, 8},
    {11, 0, 9},
    {11, 1, 10},
    {11, 2, 10},
    {11, 3, 10},
    {11, 4, 10},
    {11, 5, 11},
    {11, 6, 12},
    {12, 0, 13},
    {12, 5, 14},
    {13, 0, 13},
    {13, 5, 14},
    {14, 0, 13},
    {14, 5, 14},
    {15, 0, 18},
    {15, 1, 16},
    {15, 2, 16},
    {15, 3, 16},
    {15, 4, 16},
    {15, 5, 19},
    {16, 0, 49},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuStatFrameLeft[14] = {
    {0, 0, 15}, {0, 1, 16}, {0, 2, 16}, {0, 3, 16}, {0, 4, 16}, {0, 5, 17}, {1, 0, 9}, {1, 1, 10}, {1, 2, 10}, {1, 3, 10}, {1, 4, 10}, {1, 5, 11}, {1, 6, 12}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuStatFrameMiddle[3] = {
    {2, 0, 13},
    {2, 5, 14},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuStatFrameRight[8] = {
    {18, 0, 18}, {18, 1, 16}, {18, 2, 16}, {18, 3, 16}, {18, 4, 16}, {18, 5, 19}, {19, 0, 49}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuCaptionLeft[4] = {
    {0, 0, 40},
    {0, 1, 43},
    {0, 2, 45},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuCaptionMiddle[3] = {
    {1, 0, 41},
    {1, 2, 46},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuCaptionRight[4] = {
    {12, 0, 42},
    {12, 1, 44},
    {12, 2, 47},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuClockCaption[6] = {
    {0, 0, 48}, {0, 2, 45}, {1, 2, 46}, {2, 2, 46}, {3, 2, 46}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuFormationFrameLeft[11] = {
    {0, 0, 28}, {0, 1, 29}, {0, 2, 29}, {0, 3, 29}, {0, 4, 36}, {1, 0, 9}, {1, 1, 10}, {1, 2, 10}, {1, 3, 10}, {1, 4, 37}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuFormationFrameMiddle[3] = {
    {2, 0, 13},
    {2, 4, 38},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuFormationFrameRight[7] = {
    {8, 0, 18}, {8, 1, 16}, {8, 2, 16}, {8, 3, 16}, {8, 4, 39}, {9, 0, 49}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuCommandFrame[8] = {
    {0, 0, 50}, {0, 2, 51}, {1, 2, 52}, {2, 2, 52}, {3, 2, 52}, {4, 2, 52}, {5, 2, 53}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuCommandFrameSelected[8] = {
    {0, 0, 54}, {0, 2, 55}, {1, 2, 56}, {2, 2, 56}, {3, 2, 56}, {4, 2, 56}, {5, 2, 57}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuEquipCompareSprites[14] = {
    {0, 0, 11}, {1, 0, 12}, {4, 0, 1}, {5, 0, 1}, {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1}, {10, 0, 1}, {11, 0, 1}, {12, 0, 9}, {14, 0, 10}, {15, 0, 3}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuListTab2OffSprites[4] = {
    {0, 0, 11},
    {1, 0, 20},
    {2, 0, 12},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuInventoryTab1OffSprites[4] = {
    {15, 0, 9},
    {17, 0, 10},
    {18, 0, 21},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuListTab2OnSprites[4] = {
    {0, 0, 11},
    {1, 0, 45},
    {2, 0, 12},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuInventoryTab1OnSprites[4] = {
    {15, 0, 9},
    {17, 0, 10},
    {18, 0, 46},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuListTab1OffSprites[4] = {
    {15, 0, 9},
    {17, 0, 10},
    {18, 0, 31},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuListTab1OnSprites[4] = {
    {15, 0, 9},
    {17, 0, 10},
    {18, 0, 47},
    {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuExperienceSprites[30] = {
    {0, 0, 11}, {1, 0, 12}, {4, 0, 1}, {5, 0, 1}, {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1}, {10, 0, 9}, {12, 0, 10}, {13, 0, 3}, {0, 3, 4},  {0, 4, 4},  {13, 3, 8}, {13, 4, 8},
    {0, 5, 5},  {1, 5, 6},  {2, 5, 6}, {3, 5, 6}, {4, 5, 6}, {5, 5, 6}, {6, 5, 6}, {7, 5, 6}, {8, 5, 6},  {9, 5, 6},   {10, 5, 6}, {11, 5, 6}, {12, 5, 6}, {13, 5, 7}, {0, 0, SPRITE_RUN_END},
};

SpriteRunPart g_MenuEquipStatSprites[30] = {
    {0, 0, 23},  {1, 0, 24},  {2, 0, 24},  {3, 0, 24},  {4, 0, 24},  {5, 0, 25},  {6, 0, 26},  {7, 0, 26},  {8, 0, 27},  {9, 0, 9},
    {9, 1, 10},  {9, 2, 10},  {9, 3, 10},  {9, 4, 10},  {9, 5, 11},  {9, 6, 12},  {10, 0, 13}, {10, 5, 14}, {11, 0, 13}, {11, 5, 14},
    {12, 0, 13}, {12, 5, 14}, {13, 0, 18}, {13, 1, 16}, {13, 2, 16}, {13, 3, 16}, {13, 4, 16}, {13, 5, 19}, {14, 0, 49}, {0, 0, SPRITE_RUN_END},
};

/* clang-format off */
SpriteRunPart g_SaveSlotFrameSprites[73] = {
    {0, 0, 0}, {3, 0, 1}, {4, 0, 1}, {5, 0, 1},
    {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1},
    {0, 2, 20}, {6, 2, 21}, {7, 2, 21}, {8, 2, 21},
    {9, 2, 21}, {10, 0, 8}, {11, 0, 9}, {12, 0, 13},
    {13, 0, 13}, {14, 0, 13}, {15, 0, 15}, {11, 1, 10},
    {15, 1, 16}, {11, 2, 10}, {15, 2, 16}, {11, 3, 10},
    {15, 3, 16}, {11, 4, 10}, {15, 4, 16}, {11, 5, 11},
    {11, 6, 12}, {12, 5, 14}, {13, 5, 14}, {14, 5, 14},
    {15, 5, 17}, {16, 0, 9}, {17, 0, 13}, {18, 0, 13},
    {19, 0, 13}, {20, 0, 15}, {16, 1, 10}, {20, 1, 16},
    {16, 2, 10}, {20, 2, 16}, {16, 3, 10}, {20, 3, 16},
    {16, 4, 10}, {20, 4, 16}, {16, 5, 11}, {16, 6, 12},
    {17, 5, 14}, {18, 5, 14}, {19, 5, 14}, {20, 5, 17},
    {21, 0, 9}, {22, 0, 13}, {23, 0, 13}, {24, 0, 13},
    {25, 0, 18}, {21, 1, 10}, {25, 1, 16}, {21, 2, 10},
    {25, 2, 16}, {21, 3, 10}, {25, 3, 16}, {21, 4, 10},
    {25, 4, 16}, {21, 5, 11}, {21, 6, 12}, {22, 5, 14},
    {23, 5, 14}, {24, 5, 14}, {25, 5, 19}, {25, 5, 19},
    {0, 0, SPRITE_RUN_END},
};
