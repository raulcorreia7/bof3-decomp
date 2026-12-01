/* The master menu steps: the offer, the farewell and the skill lessons. */
#include "sisyou_00.h"

/* Request the active master's panel message once, then latch the UI state. */
static inline void Master_RunActivePanelMessage(u8* state) {
    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
    *state           = GAME_REQUEST_MESSAGE;
    g_MenuMasterStep = MASTER_STEP_APPLY_MODE;
}

/* The caller passes the state pointer so its saved register matches the original. */
static inline void Master_RequestMasterMessage(u8* state, s32 offset) {
    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + offset));
    *state = GAME_REQUEST_MESSAGE;
    g_MenuMasterSubStep++;
}

/* Sisyou step table: the seven step handlers Master_Start, Master_RunGreeting, Master_RunOffer, Master_RunEnroll, Master_RunQuit, Master_RunLesson and Menu_ApplyMasterMode, indexed by the step byte g_MenuMasterStep. */

MATCH void Menu_UpdateMaster(void) {
    SYS_DISPATCH_BYTE(g_MasterMenuStepHandlers, g_MenuMasterStep);
}

/* Panel-lock flag owned by the main executable. */

/* FAKE: retail materializes the byte address at each read; the record member reuses one. */
/* func_801D2614 */
MATCH void Master_Start(void) {
    s32 step;

    if (SYS_TestFlag(D_8014554F, g_SceneEventSelection) != 0) {
        step = MASTER_STEP_LESSON;
    } else if (g_SceneEventSelection == MASTER_DEIS) {
        MESSAGE_START_WAIT(MASTER_MESSAGE_DEIS_UNAVAILABLE);
        step = MASTER_STEP_APPLY_MODE;
    } else {
        step = MASTER_STEP_GREETING;
    }
    g_MenuMasterStep = step;
}

/* Sub-handler table of sisyou step 1 (g_MasterMenuStepHandlers[1] is Master_RunGreeting); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2688 */
MATCH void Master_RunGreeting(void) {
    SYS_DISPATCH_BYTE(g_MasterGreetingStepHandlers, g_MenuMasterSubStep);
}

/* Bit-array base owned by the main executable; only its address is taken. */

/* Panel-lock flag owned by the main executable. */

/* FAKE: retail materializes the byte address at each read; the record member reuses one. */
/* func_801D26C4 */
MATCH void Master_GreetingStart(void) {
    SYS_SetFlag(D_8014554C, g_SceneEventSelection);
    MESSAGE_START_WAIT(g_MenuMasterMessageIds[g_SceneEventSelection]);
    g_MenuMasterSubStep++;
}

/* Panel-lock flag owned by the main executable. */

/* func_801D2738 */
MATCH void Master_GreetingEnd(void) {
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    SYS_SetFlag(D_8014554F, g_SceneEventState.selection);
    g_MenuMasterStep    = MASTER_STEP_ENROLL;
    g_MenuMasterSubStep = 0;
}

/* Sub-handler table of sisyou step 2 (g_MasterMenuStepHandlers[2] is Master_RunOffer); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D278C */
MATCH void Master_RunOffer(void) {
    SYS_DISPATCH_BYTE(g_MasterOfferStepHandlers, g_MenuMasterSubStep);
}

/* Panel-lock flag owned by the main executable. */

MATCH void Master_StartOffer(void) {
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_OFFER));
    g_MenuMasterSubStep++;
}

/* func_801D282C */
MATCH void Master_WaitOfferReply(void) {
    u8* state = &g_GameStateIndex;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_OFFER_REPLY);
}

/* Panel-lock flag owned by the main executable. */

/* Work-entry count and the two strided per-entry tables (0x140-byte work records, 0xA4-byte stock records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D28B0 */
MATCH void Master_TestAllEnrolled(void) {
    s32 i;

    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id != g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterStep    = MASTER_STEP_ENROLL;
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_ALL_ENROLLED));
    g_MenuMasterSubStep++;
}

/* func_801D29C8 */
MATCH void Master_WaitAllEnrolledReply(void) {
    u8* state = &g_GameStateIndex;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_ALL_ENROLLED_QUERY);
}

/* Work-entry count and the two strided per-entry tables (0x140-byte work records, 0xA4-byte stock records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D2A4C */
MATCH void Master_TestPupils(void) {
    s32 i;

    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id == g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterStep    = MASTER_STEP_QUIT;
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_NO_PUPILS));
    g_MenuMasterSubStep++;
}

/* func_801D2B64 */
MATCH void Master_StartFarewell(void) {
    u8* state = &g_GameStateIndex;

    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
    *state              = GAME_REQUEST_MESSAGE;
    g_MenuMasterStep    = MASTER_STEP_APPLY_MODE;
    g_MenuMasterSubStep = 0;
}

/* Sub-handler table of sisyou step 3 (g_MasterMenuStepHandlers[3] is Master_RunEnroll); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2BE8 */
MATCH void Master_RunEnroll(void) {
    SYS_DISPATCH_BYTE(g_MasterEnrollStepHandlers, g_MenuMasterSubStep);
}

/* func_801D2C24 */
MATCH void Master_PickApprentice(void) {
    func_801D0DD4((u16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_PICK_APPRENTICE), 0);
}

/* func_801D2C64 */
MATCH void Master_ConfirmEnroll(void) {
    func_801D10AC((u16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_CONFIRM));
}

/* Main-RAM shop state, lookup tables, and working buffers. */

/* Overlay-local master stats: 6 signed stat-bonus bytes per master id. */

/* func_801D2CA4 */
MATCH void Master_Enroll(void) {
    s32 i;
    u8* edp;

    if (g_MenuMasterBannerLock != 0) {
        MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
        g_MenuMasterStep    = MASTER_STEP_APPLY_MODE;
        g_MenuMasterSubStep = 0;
    } else {
        i = 0;
        do {
            /* FAKE: shift form avoids the phantom stack slot * 0x140 allocates. */
            g_TextVariables[0][i] = g_Characters[g_Game.members[g_MenuMasterCursor].character_index].name[i];
            i += 1;
        } while (i < 5);
        g_TextVariables[0][5]                                                                  = 0;
        edp                                                                                    = &g_SceneEventState.selection;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_id             = *edp;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_level          = g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[0] = g_MenuMasterStats[*edp].hp_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[1] = g_MenuMasterStats[*edp].ap_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[2] = g_MenuMasterStats[*edp].power_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[3] = g_MenuMasterStats[*edp].defense_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[4] = g_MenuMasterStats[*edp].agility_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[5] = g_MenuMasterStats[*edp].intelligence_bonus;
        MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[*edp] + MASTER_MESSAGE_ENROLLED));
        g_MenuMasterSubStep += 1;
    }
}

/* func_801D30C4 */
MATCH void Master_WaitEnrollReply(void) {
    u8* state = &g_GameStateIndex;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_ENROLLED_MORE_QUERY);
}

/* Panel-lock flag owned by the main executable. */

/* Stock count and the two strided per-entry tables (0x140-byte stock records, 0xA4-byte item records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D3148 */
MATCH void Master_NextEnroll(void) {
    s32 i;

    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id != g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_ALL_ENROLLED));
    g_MenuMasterSubStep++;
}

/* func_801D3258 */
MATCH void Master_WaitEnrollMessage(void) {
    u8* state = &g_GameStateIndex;

    Master_RunActivePanelMessage(state);
}

/* Sub-handler table of sisyou step 4 (g_MasterMenuStepHandlers[4] is Master_RunQuit); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D32D4 */
MATCH void Master_RunQuit(void) {
    SYS_DISPATCH_BYTE(g_MasterQuitStepHandlers, g_MenuMasterSubStep);
}

/* func_801D3310 */
MATCH void Master_PickQuitter(void) {
    func_801D0DD4((u16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_PICK_QUITTER), 1);
}

/* func_801D3350 */
MATCH void Master_ConfirmQuit(void) {
    func_801D10AC((u16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_CONFIRM));
}

/* Stock list (stride 0x140 per entry) and the character records' master id byte at +0x1B (stride 0xA4). */

/* Front-end phase byte owned by the main executable. */

/* func_801D3390 */
MATCH void Master_Quit(void) {
    s32 i;

    if (g_MenuMasterBannerLock != 0) {
        MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
        g_MenuMasterStep    = MASTER_STEP_APPLY_MODE;
        g_MenuMasterSubStep = 0;
    } else {
        for (i = 0; i < 5; i++) {
            /* FAKE: shift form avoids the phantom stack slot * 0x140 allocates. */
            g_TextVariables[0][i] = g_Characters[g_Game.members[g_MenuMasterCursor].character_index].name[i];
        }
        g_TextVariables[0][5]                                                                  = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_id             = MASTER_ID_NONE;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_level          = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[0] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[1] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[2] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[3] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[4] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[5] = 0;
        MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_DISMISSED));
        g_MenuMasterSubStep += 1;
    }
}

/* func_801D3714 */
MATCH void Master_WaitQuitReply(void) {
    u8* state = &g_GameStateIndex;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_DISMISSED_MORE_QUERY);
}

/* Panel-lock flag owned by the main executable. */

/* Stock count and the two strided per-entry tables (0x140-byte stock records, 0xA4-byte item records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D3798 */
MATCH void Master_NextQuit(void) {
    s32 i;

    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id == g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_NO_PUPILS));
    g_MenuMasterSubStep++;
}

/* func_801D38A8 */
MATCH void Master_WaitQuitMessage(void) {
    u8* state = &g_GameStateIndex;

    Master_RunActivePanelMessage(state);
}

/* Sub-handler table of sisyou step 5 (g_MasterMenuStepHandlers[5] is Master_RunLesson); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D3924 */
MATCH void Master_RunLesson(void) {
    SYS_DISPATCH_BYTE(g_MasterLessonStepHandlers, g_MenuMasterSubStep);
}

/* Panel-lock flag owned by the main executable. */

/* func_801D3960 */
MATCH void Master_LessonStart(void) {
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_OFFER));
    g_MenuMasterCursor = 0;
    g_MenuMasterSubStep++;
}

/* func_801D39CC */
MATCH static void Master_SetNameVariable(u32 entry) {
    s32 i;
    u8* name;

    i    = 0;
    name = g_Characters[entry & BYTE_MASK].name;
    do {
        g_TextVariables[0][i] = name[i];
        i += 1;
    } while (i < 5);
    g_TextVariables[0][5] = 0;
}

/* Shared frontend phase byte. */

/* Active master id; the master bit buffers follow at +0x63B and +0x693. */

/* Master-menu step counter. */

/* Master-menu flags byte. */

/* Per-master skill-grant rows: level threshold and skill id. */

/* Queued-skill name copy buffer and its pending flag. */

/* func_801D3A24 */
#ifdef NON_MATCHING
NON_MATCHING void Master_LessonGrant(void) {
    s32 rec;
    u8  chr_master;
    u8  diff;
    u8  done;
    s32 i;
    u8  skill;
    s32 k;
    u8* sel;

    done = 0;
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    sel        = &g_SceneEventSelection;
    rec        = g_Game.members[g_MenuMasterCursor].character_index;
    chr_master = g_Characters[rec].master_id;
    if (chr_master == *sel) {
        diff = g_Characters[rec].level - g_Characters[rec].master_level;
        switch (chr_master) {
            case MASTER_BAIS:
                if (diff >= 3 && !(g_PartyMenuFlags & (1 << CHAR_INDEX_TEEPO))) {
                    g_PartyMenuFlags |= 1 << CHAR_INDEX_TEEPO;
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            case MASTER_LANG:
                if (diff >= 3) {
                    if (SYS_TestFlag(sel + 0x63B, 0x6C) == 0) {
                        if (Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_CUPIDS_LYRE, 1, 0) & BYTE_MASK) {
                            SYS_SetFlag(sel + 0x63B, 0x6C);
                            Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                            done = 1;
                        }
                    }
                }
                break;
            case MASTER_LEE:
                if (diff >= 3 && !(g_PartyMenuFlags & (1 << CHAR_INDEX_REI))) {
                    g_PartyMenuFlags |= 1 << CHAR_INDEX_REI;
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            case MASTER_WYNN:
                if (diff >= 3 && !(g_PartyMenuFlags & (1 << CHAR_INDEX_MOMO))) {
                    g_PartyMenuFlags |= 1 << CHAR_INDEX_MOMO;
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            default:
                for (i = 0; i < MASTER_SKILL_COUNT; i++) {
                    if (diff < g_MenuMasterSkills[*sel][i].level) {
                        continue;
                    }
                    skill = g_MenuMasterSkills[*sel][i].ability;
                    if (BIT_ARRAY_TEST(g_LearnedAbilities, skill)) {
                        continue;
                    }
                    if (!(Char_AbilityAdd(skill, g_Game.members[g_MenuMasterCursor].character_index, 0, 0) & 0xFF)) {
                        continue;
                    }
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    for (k = 0; k < 12; k++) {
                        D_801490F8[k] = ((const u8*)(g_Abilities))[g_MenuMasterSkills[*sel][i].ability * 0x14 + k];
                    }
                    done       = 1;
                    D_80149104 = 0;
                    skill      = g_MenuMasterSkills[*sel][i].ability;
                    BIT_ARRAY_SET(g_LearnedAbilities, skill);
                    break;
                }
                break;
        }
    }
    if (done) {
        MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[*sel] + MASTER_MESSAGE_SKILL_LEARNED));
    }
    g_MenuMasterSubStep += 1;
}
#else
INCLUDE_ASM(Master_LessonGrant);
#endif

/* Panel-lock flag owned by the main executable. */

/* func_801D3E70 */
MATCH void Master_LessonNext(void) {
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    g_MenuMasterCursor++;
    if ((g_MenuMasterCursor & BYTE_MASK) < g_Game.party_size) {
        g_MenuMasterSubStep = 1;
    } else {
        g_MenuMasterStep    = MASTER_STEP_OFFER;
        g_MenuMasterSubStep = 1;
    }
}

/* Shared state step owned by the main executable. */

/* Work-entry stock list, its selector, and the per-entry stock table. */

MATCH void Menu_ApplyMasterMode(void) {
    u8 value;

    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    value = g_MenuMasterActorModes[g_SceneEventState.selection];
    if (value != GAME_NONE) {
        g_Actors[g_ScriptVars[3]].header.mode = value;
    }
    g_MenuMasterStep = MASTER_STEP_START;
    g_SceneEventState.step++;
}

/* The overlay's data block, in retail address order. */

/* Panel sprite frames handed to UI_SpriteDrawRun. */
u8 D_801D3F58[MASTER_MENU_SPRITE_BANK_SIZE] = {
    0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x03, 0x00, 0x01, 0x03, 0x02, 0x03, 0x03, 0x05, 0x04, 0x04, 0x00, 0x01, 0x04, 0x02, 0x03, 0x04, 0x05, 0x04, 0x05, 0x00, 0x01, 0x05, 0x02,
    0x03, 0x05, 0x05, 0x04, 0x06, 0x00, 0x01, 0x06, 0x02, 0x03, 0x06, 0x05, 0x04, 0x07, 0x00, 0x01, 0x07, 0x02, 0x03, 0x07, 0x05, 0x04, 0x08, 0x00, 0x01, 0x08, 0x02, 0x03, 0x08,
    0x05, 0x04, 0x09, 0x00, 0x01, 0x09, 0x02, 0x05, 0x09, 0x03, 0x06, 0x09, 0x04, 0x06, 0x09, 0x05, 0x07, 0x0A, 0x00, 0x08, 0x0B, 0x00, 0x09, 0x0B, 0x01, 0x0A, 0x0B, 0x02, 0x0A,
    0x0B, 0x03, 0x0A, 0x0B, 0x04, 0x0A, 0x0B, 0x05, 0x0B, 0x0B, 0x06, 0x0C, 0x0C, 0x00, 0x0D, 0x0C, 0x05, 0x0E, 0x0D, 0x00, 0x0D, 0x0D, 0x05, 0x0E, 0x0E, 0x00, 0x0D, 0x0E, 0x05,
    0x0E, 0x0F, 0x00, 0x12, 0x0F, 0x01, 0x10, 0x0F, 0x02, 0x10, 0x0F, 0x03, 0x10, 0x0F, 0x04, 0x10, 0x0F, 0x05, 0x13, 0x10, 0x00, 0x31, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
};

u8 D_801D3FE8[MASTER_MENU_SPRITE_090_SIZE] = {
    0x00, 0x00, 0x0F, 0x00, 0x01, 0x10, 0x00, 0x02, 0x10, 0x00, 0x03, 0x10, 0x00, 0x04, 0x10, 0x00, 0x05, 0x11, 0x01, 0x00, 0x09, 0x01,
    0x01, 0x0A, 0x01, 0x02, 0x0A, 0x01, 0x03, 0x0A, 0x01, 0x04, 0x0A, 0x01, 0x05, 0x0B, 0x01, 0x06, 0x0C, 0x00, 0x00, 0xFF, 0x00, 0x00,
};

u8 D_801D4014[MASTER_MENU_SPRITE_0BC_SIZE] = {
    0x02, 0x00, 0x0D, 0x02, 0x05, 0x0E, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
};

u8 D_801D4020[MASTER_MENU_SPRITE_0C8_SIZE] = {
    0x12, 0x00, 0x12, 0x12, 0x01, 0x10, 0x12, 0x02, 0x10, 0x12, 0x03, 0x10, 0x12, 0x04, 0x10, 0x12, 0x05, 0x13, 0x13, 0x00, 0x31, 0x00, 0x00, 0xFF,
};

/* Panel stat labels. */
u8   g_MenuLabelPower[MASTER_MENU_LABEL_SIZE]          = "Pwr";
u8   g_MenuLabelDefense[MASTER_MENU_LABEL_SIZE]        = "Def";
u8   g_MenuLabelIntelligence[MASTER_MENU_LABEL_SIZE]   = "Int";
u8   g_MenuLabelAgility[MASTER_MENU_LABEL_SIZE]        = "Agl";
char g_MenuLabelPoison[MASTER_MENU_LABEL_LONG_SIZE]    = "Pois";
char g_MenuLabelConfusion[MASTER_MENU_LABEL_LONG_SIZE] = "Conf";

/* Panel atlas records. */
/* clang-format off */
MenuPortraitSprite g_MenuPortraitAtlas[MASTER_MENU_ATLAS_COUNT] = {
    {120, 0, 176, 2},
    {40, 48, 240, 2},
    {80, 0, 32, 2},
    {160, 0, 192, 2},
    {200, 0, 208, 2},
    {40, 0, 0, 2},
    {80, 48, 208, 1},
    {0, 0, 16, 2},
    {120, 48, 224, 1},
    {120, 0, 176, 2},
    {0, 48, 224, 2},
    {160, 48, 240, 1},
};
/* clang-format on */

/* Master skill grants: {level threshold, ability id}; MASTER_SKILL_NONE marks an empty slot. */
MasterSkill g_MenuMasterSkills[MASTER_COUNT][MASTER_SKILL_COUNT] = {
    /* MASTER_BUNYAN */ {{2, ABILITY_RISKY_BLOW}, {5, ABILITY_FOCUS}, {8, ABILITY_SUPER_COMBO}, {10, ABILITY_DISEMBOWEL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_MYGAS */ {{1, ABILITY_FROST_SKILL}, {4, ABILITY_MEDITATION}, {6, ABILITY_MAGIC_BALL}, {8, ABILITY_TYPHOON_SKILL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_YGGDRASIL */ {{2, ABILITY_SANCTUARY}, {5, ABILITY_RECALL}, {8, ABILITY_SHIELD_SKILL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_DLONZO */ {{2, ABILITY_MONOPOLIZE}, {3, ABILITY_INTIMIDATE}, {4, ABILITY_STEAL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_FAHL */ {{2, ABILITY_CHARGE}, {4, ABILITY_COUNTER}, {6, ABILITY_RESIST}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_DURANDAL */ {{1, ABILITY_UNMOTIVATE}, {2, ABILITY_FEIGN_SWING}, {3, ABILITY_BACKHAND}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_GIOTTO */ {{2, ABILITY_TRUMP}, {5, ABILITY_BERSERK}, {8, ABILITY_SUDDENDEATH}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_HONDARA */ {{2, ABILITY_PURIFY_SKILL}, {5, ABILITY_KYRIE_SKILL}, {8, ABILITY_BENEDICTION}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_EMITAI */ {{2, ABILITY_BARRIER_SKILL}, {4, ABILITY_MIND_SWORD}, {6, ABILITY_ENLIGHTEN}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_DEIS */ {{2, ABILITY_INFERNO_SKILL}, {5, ABILITY_BLIZZARD_SKILL}, {8, ABILITY_MYOLLNIR_SKILL}, {11, ABILITY_SIROCCO_SKILL}, {15, ABILITY_CELERITY}, MASTER_SKILL_NONE},
    /* MASTER_HACHIO */ {{2, ABILITY_MIGHTY_CHOP}, {4, ABILITY_DEMONBANE}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_BAIS */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_LANG */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_LEE */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_WYNN */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_LADON */ {{3, ABILITY_MIND_S_EYE}, {5, ABILITY_HOLY_STRIKE}, {7, ABILITY_WARDOFLIGHT}, {9, ABILITY_AURA}, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_MERYLEEP */ {{2, ABILITY_CHARM}, {5, ABILITY_SHADOWWALK}, {8, ABILITY_WAR_SHOUT}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
};

/* Master stat bonuses: hp, ap, power, defense, agility, intelligence. */
/* clang-format off */
MasterStats g_MenuMasterStats[MASTER_COUNT] = {
    /* MASTER_BUNYAN */ {2, -2, 2, 1, 0, -3},
    /* MASTER_MYGAS */ {0, 1, -1, -1, 0, 2},
    /* MASTER_YGGDRASIL */ {-1, 1, -2, 1, 0, 2},
    /* MASTER_DLONZO */ {-1, -2, 1, 0, 1, 0},
    /* MASTER_FAHL */ {4, 0, 1, 3, -3, -3},
    /* MASTER_DURANDAL */ {0, 0, 0, 0, 0, 0},
    /* MASTER_GIOTTO */ {4, 3, -1, -1, -1, -1},
    /* MASTER_HONDARA */ {0, 1, -2, 0, 0, 1},
    /* MASTER_EMITAI */ {0, 4, -2, -2, 0, 4},
    /* MASTER_DEIS */ {-3, 3, 1, -3, 1, 3},
    /* MASTER_HACHIO */ {2, -2, 2, 1, -1, -1},
    /* MASTER_BAIS */ {0, 0, 1, 0, 0, 0},
    /* MASTER_LANG */ {0, 0, 0, 1, 0, 0},
    /* MASTER_LEE */ {0, 0, 0, 0, 0, 1},
    /* MASTER_WYNN */ {1, 0, 0, 0, 0, 0},
    /* MASTER_LADON */ {-6, -6, 2, 2, 1, 2},
    /* MASTER_MERYLEEP */ {-1, 0, -1, -1, 2, 0},
};
/* clang-format on */

u8 D_801D41BA = 0x00;
u8 D_801D41BB = 0x00;

/* Message ids the panels queue. */
s16 g_MenuMasterMessageIds[MASTER_MENU_MESSAGE_ID_COUNT] = {
    64, 0, 32, 128, 128, 0, 0, 144, 0, 43, 96, 92, 112, 132, 152, 80, 3, 0,
};

/* Step and sub-step handlers. */
Callback g_MasterMenuStepHandlers[MASTER_MENU_STEP_COUNT] = {
    Master_Start, Master_RunGreeting, Master_RunOffer, Master_RunEnroll, Master_RunQuit, Master_RunLesson, Menu_ApplyMasterMode,
};

Callback g_MasterGreetingStepHandlers[MASTER_MENU_SUBSTEP_COUNT] = {
    Master_GreetingStart,
    Master_GreetingEnd,
};

Callback g_MasterOfferStepHandlers[SISYOU_SUB2_HANDLER_COUNT] = {
    Master_StartOffer, Master_WaitOfferReply, Master_TestAllEnrolled, Master_WaitAllEnrolledReply, Master_TestPupils, Master_StartFarewell,
};

Callback g_MasterEnrollStepHandlers[SISYOU_SUB3_HANDLER_COUNT] = {
    Master_PartyListOpen, Master_PartyListSlideIn, Master_PickApprentice, Master_ConfirmEnroll, func_801D12FC, Master_Enroll, Master_WaitEnrollReply, Master_NextEnroll, Master_WaitEnrollMessage,
};

Callback g_MasterQuitStepHandlers[SISYOU_SUB4_HANDLER_COUNT] = {
    Master_PartyListOpen, Master_PartyListSlideIn, Master_PickQuitter, Master_ConfirmQuit, func_801D12FC, Master_Quit, Master_WaitQuitReply, Master_NextQuit, Master_WaitQuitMessage,
};

Callback g_MasterLessonStepHandlers[SISYOU_SUB5_HANDLER_COUNT] = {
    Master_LessonStart,
    Master_LessonGrant,
    Master_LessonNext,
};

u8 g_MenuMasterActorModes[MASTER_ACTOR_MODE_COUNT] = {
    GAME_NONE, GAME_NONE, GAME_NONE, 3, GAME_NONE, 3, GAME_NONE, GAME_NONE, GAME_NONE, 6, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, 0, 0, 0,
};

/* Shop panel state. */
u8 g_MenuMasterBannerLock = 0;
u8 g_MenuMasterStep       = 0;
u8 g_MenuMasterSubStep    = 0;
u8 g_MenuMasterPanelLock  = 0;

u8 D_801D4288               = 0;
u8 g_MenuMasterScrollOffset = 0;
u8 g_MenuMasterCursor       = 0;
