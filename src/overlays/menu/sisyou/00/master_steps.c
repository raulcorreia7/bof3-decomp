/* The master menu steps: the offer, the farewell and the skill lessons. */
#include "sisyou_00.h"

/* Sisyou step table: the seven step handlers Master_Start, Master_RunGreeting, Master_RunOffer, Master_RunEnroll, Master_RunQuit, Master_RunLesson and Menu_ApplyMasterMode, indexed by the step byte g_MenuMasterStep. */

MATCH static void Menu_UpdateMaster(void) {
    SYS_DISPATCH_BYTE(g_MasterMenuStepRoutines, g_MenuMasterStep);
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

/* Sub-handler table of sisyou step 1 (g_MasterMenuStepRoutines[1] is Master_RunGreeting); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2688 */
MATCH void Master_RunGreeting(void) {
    SYS_DISPATCH_BYTE(g_MasterGreetingStepRoutines, g_MenuMasterSubStep);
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

/* Sub-handler table of sisyou step 2 (g_MasterMenuStepRoutines[2] is Master_RunOffer); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D278C */
MATCH void Master_RunOffer(void) {
    SYS_DISPATCH_BYTE(g_MasterOfferStepRoutines, g_MenuMasterSubStep);
}

/* Panel-lock flag owned by the main executable. */

MATCH void Master_StartOffer(void) {
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_OFFER));
    g_MenuMasterSubStep++;
}

/* func_801D282C */
MATCH void Master_WaitOfferReply(void) {
    u8* state = &g_GameStateIndex;

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_OFFER_REPLY);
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

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_ALL_ENROLLED_QUERY);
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

/* Sub-handler table of sisyou step 3 (g_MasterMenuStepRoutines[3] is Master_RunEnroll); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2BE8 */
MATCH void Master_RunEnroll(void) {
    SYS_DISPATCH_BYTE(g_MasterEnrollStepRoutines, g_MenuMasterSubStep);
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

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_ENROLLED_MORE_QUERY);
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

    MasterMenuRunActivePanelMessage(state);
}

/* Sub-handler table of sisyou step 4 (g_MasterMenuStepRoutines[4] is Master_RunQuit); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D32D4 */
MATCH void Master_RunQuit(void) {
    SYS_DISPATCH_BYTE(g_MasterQuitStepRoutines, g_MenuMasterSubStep);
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
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_id             = 0xFF;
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

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_DISMISSED_MORE_QUERY);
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

    MasterMenuRunActivePanelMessage(state);
}

/* Sub-handler table of sisyou step 5 (g_MasterMenuStepRoutines[5] is Master_RunLesson); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D3924 */
MATCH void Master_RunLesson(void) {
    SYS_DISPATCH_BYTE(g_MasterLessonStepRoutines, g_MenuMasterSubStep);
}

/* Panel-lock flag owned by the main executable. */

/* func_801D3960 */
MATCH void Master_LessonStart(void) {
    MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_OFFER));
    g_MenuMasterCursor = 0;
    g_MenuMasterSubStep++;
}

MATCH static void func_801D39CC(u32 entry) {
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
                    func_801D39CC(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            case MASTER_LANG:
                if (diff >= 3) {
                    if (SYS_TestFlag(sel + 0x63B, 0x6C) == 0) {
                        if (Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_CUPIDS_LYRE, 1, 0) & BYTE_MASK) {
                            SYS_SetFlag(sel + 0x63B, 0x6C);
                            func_801D39CC(g_Game.members[g_MenuMasterCursor].character_index);
                            done = 1;
                        }
                    }
                }
                break;
            case MASTER_LEE:
                if (diff >= 3 && !(g_PartyMenuFlags & (1 << CHAR_INDEX_REI))) {
                    g_PartyMenuFlags |= 1 << CHAR_INDEX_REI;
                    func_801D39CC(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            case MASTER_WYNN:
                if (diff >= 3 && !(g_PartyMenuFlags & (1 << CHAR_INDEX_MOMO))) {
                    g_PartyMenuFlags |= 1 << CHAR_INDEX_MOMO;
                    func_801D39CC(g_Game.members[g_MenuMasterCursor].character_index);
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
                    func_801D39CC(g_Game.members[g_MenuMasterCursor].character_index);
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
