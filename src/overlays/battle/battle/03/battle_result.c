#include "battle_03.h"
#include "hooks/viewport.h"
#include "hooks/gameplay.h"

/* The battle result: the end overlay load and the reload of party sprites, audio and text. */
#include "hooks/mods.h"

/* func_801D6774 */
MATCH void Battle_UpdateResult(void) {
    g_BattleResultStepHandlers[g_Battle.phase.step]();
}

/* func_801D67B0 */
MATCH void Battle_RunResultFormEnd(void) {
    g_BattleResultFormEndSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D67EC */
MATCH void Battle_ResultFormEndBegin(void) {
    u8 count = g_BattleSubStep;

    g_UIPanelMode           = 0;
    g_Battle.selection      = 0;
    g_Battle.phase.sub_step = count + 1;
}

/* finds the next local battler record with neither the 1 nor the 2 flag, marks it 0x2000, clears the first
 * three slot flags when its state is not 4, records it in the group slot and advances the selection counters.
 */
/* func_801D6818 */
MATCH void Battle_ResultFormEndSpawn(void) {
    u8 index;
    u8 slot;

    if (BATTLE_PARTY_CURSOR < g_BattlePartyCount) {
        do {
            if (Battle_SlotIsBlocked(BATTLE_PARTY_CURSOR) == 0u) {
                if (((g_Game.members[BATTLE_PARTY_CURSOR].u.turn.action_flags.value &
                      BATTLER_ACTION_DRAGON_FORM_QUEUED) != 0u) ||
                    ((g_Game.members[BATTLE_PARTY_CURSOR].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) !=
                     0u)) {
                    g_Game.members[BATTLE_PARTY_CURSOR].u.turn.damage_flags.value |= BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
                    if (g_Game.members[BATTLE_PARTY_CURSOR].chr.character_id == CHAR_ID_REI) {
                        slot                               = (u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 11u);
                        g_BattleEffects[slot].target.party = &g_Game.members[BATTLE_PARTY_CURSOR];
                    } else {
                        for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
                            s_BattleBattlerTemplates[index].u.turn.action_flags.value &=
                                ~BATTLER_ACTION_DRAGON_FORM_QUEUED;
                        }
                        slot                               = (u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 12u);
                        g_BattleEffects[slot].target.party = &g_Game.members[BATTLE_PARTY_CURSOR];
                    }
                    BATTLE_PARTY_CURSOR += 1u;
                    BATTLE_ENTRANCE_STEP += 1u;
                    return;
                }
            }
            BATTLE_PARTY_CURSOR += 1u;
        } while (BATTLE_PARTY_CURSOR < g_BattlePartyCount);
    }
    BATTLE_ENTRANCE_STEP += 1u;
}

/* completes the battle setup pass: waits while a record holds the pending bit, backs the state counter off
 * on an inconsistent selection, otherwise resets each local record's presentation, runs the followups and hands the
 * front end to the EMI loader.
 */
/* func_801D6A14 */
MATCH void Battle_LoadEndOverlay(void) {
    u8  i;
    u8* step;

    i = 0u;
    if (g_BattlePartyCount != 0u) {
        do {
            if ((g_Game.members[i].u.turn.damage_flags.value & BATTLER_DAMAGE_FORM_EFFECT_PLAYING) != 0u) {
                return;
            }
            i += 1u;
        } while (i < g_BattlePartyCount);
    }
    if (g_BattleSelection != g_Battle.party_count) {
        g_BattleSubStep -= 1u;
        return;
    }
    if ((g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) == 0u) {
        i = 0u;
        if (i < g_BattleSelection) {
            do {
                PartyMember* work = &g_Game.members[i];

                SELF_SET(work);
                if (HAS_STATUS(g_Game.members[i], STATUS_EGG)) {
                    g_Game.members[i].chr.hp        = g_Game.members[i].chr.stats.max_hp;
                    g_Game.members[i].chr.ap        = g_Game.members[i].chr.stats.max_ap;
                    g_Game.members[i].chr.willpower = g_Game.members[i].chr.stats.willpower;
                    Battle_CureStatus(i, g_Game.members[i].chr.status & ~STATUS_KO);
                }
                Battle_CureStatus(i, g_Game.members[i].chr.status & STATUS_CURE_MASK);
                GFX_PaletteFreeFadeTarget(work);
                Battle_RestoreQueuedItem(i);
                i += 1u;
            } while (i < g_Battle.party_count);
        }
        g_Battle.action_lock = 0u;
    }
    if (BATTLE_IS_RANDOM()) {
        u8 flags = g_Battle.outcome.result;

        if ((flags & 0x1u) != 0u) {
            g_Battle.phase.step = 2u;
        }
        if ((flags & BATTLE_RESULT_VICTORY) != 0u) {
            g_Battle.phase.step = 1u;
        }
    }
    g_BattleChooseEndingHook();
    SND_SetBankLayout(0u);
    step = &g_Battle.phase.step;
    if (*step == 1u) {
        EMI_ArchiveLoad(EMI_SLOT_BATL_END);
    }
    if (*step == 2u) {
        EMI_ArchiveLoad(EMI_SLOT_BATL_OVR);
    }
    g_Battle.phase.sub_step = 0u;
}

/* func_801D6C84 */
MATCH void Battle_RunResultVictory(void) {
    g_BattleResultVictorySubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D6CC0 */
MATCH void Battle_ResultVictoryStart(void) {
    if (ACTOR_IN_USE(g_Game.members[0])) {
        g_Game.members[0].header.mode = 2u;
    }
    if (ACTOR_IN_USE(g_Game.members[1])) {
        g_Game.members[1].header.mode = 2u;
    }
    if (ACTOR_IN_USE(g_Game.members[2])) {
        g_Game.members[2].header.mode = 2u;
    }
    if ((g_Battle.outcome.options & BATTLE_OPT_KEEP_BGM) == 0u) {
        SND_SeqStopAll();
        SND_SeqPlay(0, 1, 0x64, 0x64);
    }
    Battle_OpenPanel();
    Battle_PlayVictorySE();
    g_Battle.phase.sub_step += 1u;
}

/* func_801D6D90 */
MATCH void Battle_ResultVictoryWait(void) {
    if ((EMI_IsReady() != 0) && (g_PadStates[0].pressed != 0)) {
        volatile u8* state = &g_Battle.phase.sub_step;

        *state += 1;
    }
}

/* func_801D6DE4 */
MATCH void Battle_RunResultDefeat(void) {
    g_BattleResultDefeatSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D6E20 */
MATCH void Battle_ResultDefeatStart(void) {
    if ((g_Battle.outcome.options & BATTLE_OPT_KEEP_BGM) == 0u) {
        SND_SeqStopAll();
        SND_SeqPlay(0, 2, 0x64, 0x64);
    }
    Battle_OpenPanel();
    Battle_SetSlotEvent(0, 2, 0, 0, 255, UI_MessageGetText(BATTLE_TEXT_PARTY_WIPED_OUT));
    g_Battle.phase.sub_step += 1u;
}

/* func_801D6EAC */
MATCH void Battle_ResultDefeatWait(void) {
    if (EMI_IsReady() != 0) {
        volatile u8* state = &g_Battle.phase.sub_step;

        *state += 1;
    }
}

/* func_801D6EEC */
MATCH void Battle_RunResultReload(void) {
    g_BattleResultReloadSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D6F28 */
MATCH void Battle_ReloadPartySprites(void) {
    u8 i;

    i = 0u;
    if (g_BattlePartyCount != 0u) {
        do {
            if ((g_Game.members[i].u.turn.damage_flags.value & BATTLER_DAMAGE_FORM_EFFECT_PLAYING) != 0u) {
                return;
            }
            i += 1u;
        } while (i < g_BattlePartyCount);
    }
    if (g_Battle.selection != g_Battle.party_count) {
        g_BattleSubStep -= 1u;
        return;
    }
    SND_SetBankLayout(0u);
    i = 0u;
    if (g_BattlePartyCount != 0u) {
        do {
            Battle_CureStatus(i, g_Game.members[i].chr.status & STATUS_CURE_MASK);
            GFX_PaletteFreeFadeTarget(&g_Game.members[i]);
            i += 1u;
        } while (i < g_Battle.party_count);
    }
    for (i = 0u; i < g_BattlePartyCount; i++) {
        if (ACTOR_IN_USE(g_Game.members[i])) {
            PartyMember* work = &g_Game.members[i];
            u16          half = work->script_pc;

            SELF_SET(work);
            Script_Stage(work->script_record, (u16)(half - 2u), MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800);
        }
    }
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    {
        volatile u8* state = &g_Battle.phase.sub_step;

        *state += 1u;
    }
}

/* func_801D7108 */
MATCH void Battle_ReloadAreaAudio(void) {
    if (EMI_IsReady() != 0) {
        volatile u8* state = &g_Battle.phase.sub_step;

        g_EmiStreamFlags |= 0x20u;
        EMI_ArchiveLoad(g_GameArea.area_id + EMI_SLOT_AREA);
        *state += 1u;
    }
}

/* func_801D716C */
MATCH void Battle_WaitAreaReload(void) {
    if (EMI_IsReady() != 0) {
        g_Battle.phase.step     = 4;
        g_Battle.phase.sub_step = 0;
    }
}

/* func_801D71A4 */
MATCH void Battle_RunResultWriteBack(void) {
    g_BattleResultWriteBackSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D71E0 */
MATCH void Battle_ReloadFieldText(void) {
    /* FAKE: volatile-drop cast lets the scheduler hoist the
     * epilogue load above the store. */
    u8* state = (u8*)&g_Battle.phase.sub_step;

    Battle_SaveMemberStats(0);
    Battle_SaveMemberStats(1);
    Battle_SaveMemberStats(2);
    UI_PanelResetTasks();
    EMI_ArchiveLoad(EMI_SLOT_AFLDKWA);
    *state = *state + 1;
}

/* func_801D7234 */
MATCH void Battle_ReloadMusicBank(void) {
    u32          action;
    u8           sep_slot;
    u8           sequence;
    u8           state;
    u8           flag;
    u16          template_id;
    volatile u8* counter;

    if (EMI_IsReady() != 0) {
        g_Battle.end_hook();
        if ((g_Battle.outcome.options & BATTLE_OPT_KEEP_BGM) == 0u) {
            SND_SeqStopAll();
            action = g_SaveData.snd_bgm_id;
            if (action != 0xFFu) {
                sep_slot             = g_BGMTracks[action].sep_slot;
                state                = g_EmiStreamFlags;
                flag                 = g_Battle.outcome.result;
                g_EmiPendingSepSlot  = sep_slot;
                sequence             = g_BGMTracks[action].sequence;
                g_EmiStreamFlags     = state | 0x20u;
                g_EmiPendingSequence = sequence;
                if ((flag & 0x10u) != 0u) {
                    g_EmiStreamFlags = state | 0x60u;
                }
                template_id           = g_BGMTracks[action].bank_slot;
                g_Battle.step_counter = template_id;
                EMI_ArchiveLoad(template_id);
            } else {
                g_Battle.outcome.result |= BATTLE_RESULT_NO_BGM;
            }
        }
        counter = &g_Battle.phase.sub_step;
        *counter += 1u;
    }
}

/* arms every active local battler's queued action, clears the battle
 * state bundle, and advances the shared scene counter.
 */
/* func_801D7350 */
MATCH void Battle_WriteBackParty(void) {
    s32           i;
    u32           index;
    u32           off;
    u32           rec;
    u8            value;
    volatile u16* counter;
    u16           count;

    Battle_ClearEnemyBattlers();
    i = 0;
    Battle_ClearEffectSlots();
    if (g_Battle.party_count != 0) {
        do {
            index = i & BYTE_MASK;
            off   = index * sizeof(PartyMember);
            if ((g_Game.members[index].chr.status & STATUS_KO) != 0u) {
                rec                                  = g_Game.members[index].character_index;
                value                                = g_SaveData.characters[rec].fatigue;
                g_SaveData.characters[rec].hp        = 1;
                g_SaveData.characters[rec].willpower = 1;
                if (value < 5u) {
                    g_SaveData.characters[rec].fatigue = value + 1;
                }
                g_SaveData.characters[rec].status &= ~STATUS_KO;
                g_SaveData.characters[rec].party_flags &= 0xFBu;
                Char_RebuildStats(&g_SaveData.characters[rec]);
            }
            i += 1;
        } while ((u32)(i & BYTE_MASK) < g_Battle.party_count);
    }
    Battle_CopyCharactersToMembers();
    counter                      = &g_GameEntrySubstate;
    count                        = *counter;
    g_Battle.outcome.event_flags = 0;
    BATTLE_SET_PHASE_UI(BATTLE_MODE_ENTRANCE, 0);
    g_Battle.ui_mode = 0;
    *counter         = count + 1;
    (void)HOOK_EVENT(HOOK_BATTLE_END, 4);
}

/* func_801D74D4 */
MATCH void Battle_ResultWaitWindow(void) {
    volatile u8* counter;
    u8           steps;

    if (WINDOW_EFFECT_IDLE()) {
        counter         = &g_Battle.phase.sub_step;
        steps           = *counter;
        g_AreaDrawFlags = 0;
        *counter        = steps - 1;
    }
}

/* Merged from battle_panels.c */
/* The party and enemy panels the battle draws. */

#define BATTLE_PANEL_FRAME_COLOR BATTLE_WINDOW_COLORS[((s8)g_SaveData.window_style * 32) | 16]

/* Draws the four bevel border rails around a battle panel. */
static inline void Battle_DrawBevelBorder(s16 x, s16 y, s16 width, s16 height, u8 r, u8 g, u8 b) {
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 2), (s16)(x + width), (s16)(y + 2), r, g, b);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 3), (s16)(x + 2), (s16)(y + height), r, g, b);
    Battle_DrawBlendedLine((s16)(x + width), (s16)(y + 2), (s16)(x + width), (s16)(y + height), r, g, b);
    Battle_DrawBlendedLine((s16)(x + 2), (s16)(y + height), (s16)(x + width), (s16)(y + height), r, g, b);
}

/* Draw the battle panel frame, its two glyphs and the horizontal rails. */
static inline void Battle_DrawBevelFrame(s32 x, s32 y, s32 type, s32 bevel, s32 width) {
    u16 color;
    u8  r;
    u8  g;
    u8  b;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;
    Battle_DrawWindowTile((s16)x, (s16)(y + 2), type, 1);
    Battle_DrawFrameBevel((s16)x, (s16)y, bevel, 1);
    Battle_DrawFrameBevel((s16)x, (s16)(y + 0x11), bevel + 1, 1);
    Battle_DrawBevelBorder((s16)x, (s16)y, (s16)width, 0x10, r, g, b);
}

static void Battle_DrawIcon(u8 clut_index, u16 x, u16 y, u16 width, u8 height, u8 shade);

/* Draws one battle panel per party member: the frame, the member's name and
 * status glyph, the HP and AP values and the rails around the row. */
/* func_801D750C */
MATCH void Battle_DrawPartyPanel(s16 x, s16 y) {
    s16 column_x;
    s8  clut;
    u16 color;
    u8  i;
    u8  r;
    u8  g;
    u8  b;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    Battle_DrawFrameBevel(x, y, ((g_Battle.party_count * 2) + BATTLE_BEVEL_PARTY_1_TOP - 2) & 0xFE, 1);
    Battle_DrawFrameBevel(x, (s16)(y + 0x18),
                          ((g_Battle.party_count * 2) + BATTLE_BEVEL_PARTY_1_BOTTOM - 2) & BYTE_MASK, 1);
    Battle_DrawWindowTile(x, (s16)(y + 2), (g_Battle.party_count + 0xD) & BYTE_MASK, 1);
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;
    for (i = 0; i < g_Battle.party_count; i++) {
        column_x = x + 0x14;
        Battle_DrawTile(column_x, (s16)(y + 0xE), 9, 0, 0);
        Battle_DrawGaugeBar(column_x, (s16)(y + 0xE), g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.hp_bar,
                            g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].flags, 0);
        if (g_Game.members[i].chr.stats.max_ap != 0) {
            Battle_DrawPanelLine(column_x, (s16)(y + 0xE),
                                 (s16)(x + (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.ap_bar + 0x14)),
                                 (s16)(y + 0xE), 100, 0, 200);
            if (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].ap_extra_bar != 0) {
                Battle_DrawPanelLine((s16)(x + (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.ap_bar + 0x14)),
                                     (s16)(y + 0xE),
                                     (s16)(g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].ap_extra_bar +
                                           (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.ap_bar + column_x)),
                                     (s16)(y + 0xE), 200, 0, 0);
            }
        }
        if (g_Game.members[i].chr.status & STATUS_KO) {
            clut = 2;
        } else {
            clut = (g_Game.members[i].chr.status & STATUS_AILMENT_MASK) != 0;
        }
        UI_TextDrawString((s16)(x + 6), (s16)(y + 5), clut, CHARACTER_NAME_LENGTH, g_Game.members[i].chr.name);
        Battle_DrawStatLabel((u16)(x + 0x3A), (u16)(y + 6), 1);
        Battle_DrawStatLabel((u16)(x + 4), (u16)(y + 0xE), 0);
        if (g_Game.members[i].chr.status & STATUS_KO) {
            clut = 2;
        } else {
            clut = (g_Game.members[i].chr.status >> 0xB) & 4;
        }
        Battle_DrawSmallNumber((s16)(x + 0x48), (s16)(y + 0xF), clut, g_Game.members[i].chr.hp);
        if (g_Game.members[i].chr.ap == 0 || (g_Game.members[i].chr.status & STATUS_KO)) {
            clut = 2;
        } else {
            clut = (g_Game.members[i].chr.ap < (g_Game.members[i].chr.stats.max_ap >> 2)) << 2;
        }
        Battle_DrawSmallNumber((s16)(x + 0x48), (s16)(y + 8), clut, g_Game.members[i].chr.ap);
        Battle_DrawBevelBorder(x, y, 0x5D, 0x17, r, g, b);
        x += 0x5E;
    }
}

/* FAKE: the panel calls pass full coordinates and sizes. Narrowing here changes the frame from 56 to 48 bytes. */
#define DRAW_PANEL_CELL FAKE_NO_PROTO(UI_IconDrawCell)

/* The battle panels. Each panel has an (x, y) offset pair in D_801EAE94 and a
 * width in g_Battle.panel_widths; panels 0-4 are the queued battle panels and panels 5-6
 * the two entrance origins. g_Battle.panel_slot names the selected panel slot. */

/* draws the queued battle panels and the two entrance origins around (x, y), each quad sized by the
 * width of its own panel.
 */
/* func_801D7A40 */
MATCH void Battle_DrawPanels(s16 x, s16 y) {
    u8  panel_index;
    u8  panel_width;
    u8  shade;
    u8* entrance_widths;

    shade = 0;
    for (panel_index = 0; panel_index < BATTLE_PANEL_SLOT_COUNT; panel_index++) {
        if (panel_index != g_Battle.panel_slot) {
            shade = 0x80;
            /* Panels 2 and 3 use shade 0x40 instead of 0x80 while the battle
             * message slot's word at +0x128 has 0x2 set. */
            if ((panel_index == 0x2 || panel_index == 3) &&
                (g_BattleMessageSlot->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                shade = 0x40;
            }
            panel_width = g_Battle.panel_widths[panel_index];
            DRAW_PANEL_CELL(panel_index, x + s_BattlePanelOffsets[panel_index].x - (panel_width >> 1),
                            y + s_BattlePanelOffsets[panel_index].y - (panel_width >> 1),
                            panel_width + BATTLE_PANEL_SIZE, panel_width + BATTLE_PANEL_SIZE, shade);
        }
    }
    if (g_Battle.panel_slot < BATTLE_PANEL_SLOT_COUNT) {
        shade = 0x80;
        if ((g_Battle.panel_slot == 0x2 || g_Battle.panel_slot == 3) &&
            (g_BattleMessageSlot->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
            shade = 0x40;
        }
    }
    panel_width = g_Battle.panel_widths[g_Battle.panel_slot];
    if (panel_width == 0) {
        DRAW_PANEL_CELL(g_Battle.panel_slot, x + s_BattlePanelOffsets[g_Battle.panel_slot].x,
                        y + s_BattlePanelOffsets[g_Battle.panel_slot].y, BATTLE_PANEL_SIZE, BATTLE_PANEL_SIZE, shade);
    } else {
        Battle_DrawIcon(g_Battle.panel_slot, (x + s_BattlePanelOffsets[g_Battle.panel_slot].x - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[g_Battle.panel_slot].y - (panel_width >> 1)),
                        (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), shade);
    }
    /* The entrance origins are the panels after the queued ones, with their
     * offsets and widths in the same two tables; a battle quad's palette row
     * follows the panel index. */
    entrance_widths = g_Battle.panel_widths + BATTLE_PANEL_SLOT_COUNT;
    panel_width     = entrance_widths[0];
    if (panel_width != 0) {
        Battle_DrawIcon(BATTLE_PANEL_SLOT_COUNT,
                        (x + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT].x - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT].y - (panel_width >> 1)),
                        (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), 0x80);
    }
    entrance_widths++;
    panel_width = entrance_widths[0];
    if (panel_width != 0) {
        Battle_DrawIcon(BATTLE_PANEL_SLOT_COUNT + 1,
                        (x + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT + 1].x - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT + 1].y - (panel_width >> 1)),
                        (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), 0x80);
    }
}

/* func_801D7D10 */
MATCH static void Battle_DrawIcon(u8 clut_index, u16 x, u16 y, u16 width, u8 height, u8 shade) {
    BattleIconPalette clut_table;
    POLY_FT4*         prim;
    s32               u0;

    clut_table = g_BattleIconPalette;
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 256, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setRGB0(prim, shade, shade, shade);
    setXY4(prim, x, y, x + (u8)width, y, x, y + height, x + (u8)width, y + height);
    u0 = clut_index * 0x18;
    setUV4(prim, u0, 224, u0 + 24, 224, u0, 248, u0 + 24, 248);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 256, 256);
    prim->clut  = (clut_table.bytes[clut_index] & 0x3F) | STAGE_PALETTE_CLUT;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801D7EB0 */
MATCH void Battle_DrawMessagePanelFrame(s32 x, s32 y) {
    Battle_DrawBevelFrame(x, y, 3, BATTLE_BEVEL_MESSAGE_TOP, 0x115);
}

/* func_801D8090 */
MATCH static void Battle_DrawSmallPanelFrame(s32 x, s32 y) {
    Battle_DrawBevelFrame(x, y, 6, BATTLE_BEVEL_SMALL_TOP, 0x45);
}

/* func_801D8270 */
MATCH void Battle_DrawEventPanelFrame(s32 x, s32 y) {
    Battle_DrawBevelFrame(x, y, 0xA, BATTLE_BEVEL_EVENT_TOP, 0x65);
}

/* func_801D8450 */
MATCH void Battle_DrawCommandLabel(u32 panel_index) {
    u8  index;
    s16 x;
    u16 y;
    u16 color;
    u8  r;
    u8  g;
    u8  b;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    index = panel_index;
    x     = g_BattleCommandFrames[index].x;
    y     = g_BattleCommandFrames[index].y;
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;
    Battle_DrawWindowTile(x, (y + 2), 5, 1);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_LABEL_TOP, 1);
    Battle_DrawFrameBevel(x, (y + 0x11), BATTLE_BEVEL_LABEL_BOTTOM, 1);
    Battle_DrawBevelBorder(x, y, 0x25, 0x10, r, g, b);
    UI_TextDraw((x + 8), (y + 3), UI_TEXT_NORMAL, 8, (u8*)(g_BattleCommandLabels + index * 2u));
}

/* Draws an enemy's name panel: the two-pass frame around the name and the dimmer lower band. */
/* func_801D8690 */
MATCH void Battle_DrawEnemyPanel(s16 x, s16 y, s32 slot) {
    s16 color_r;
    s16 color_g;
    s16 color_b;
    u16 packed_color;
    u8  index;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    index        = slot - BATTLE_PARTY_CHARACTERS_COUNT;
    packed_color = BATTLE_PANEL_FRAME_COLOR;
    color_r      = PSX_COLOR_R(packed_color) * 8;
    color_g      = (packed_color >> 2) & 0xF8;
    color_b      = (packed_color >> 7) & 0xF8;
    Battle_DrawWindowTile((s16)(x + 4), (s16)(y + 8), 8, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 6), BATTLE_BEVEL_ENEMY_TOP, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 0x19), BATTLE_BEVEL_ENEMY_BOTTOM, 1);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Battle_DrawWindowTile(x, (s16)(y + 2), 8, 0);
    Battle_DrawTile((s16)(x + 6), (s16)(y + 0xB), 9, 0, 0);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_ENEMY_TOP, 0);
    Battle_DrawFrameBevel(x, (s16)(y + 0x13), BATTLE_BEVEL_ENEMY_BOTTOM, 0);
    if (g_BattleEnemyBattlers[index].identified == 1) {
        Battle_DrawGaugeBar((s16)(x + 6), (s16)(y + 0xA), g_UIPanelCurrent->v.gauge.hp_bar, g_UIPanelCurrent->flags, 1);
    } else {
        Battle_DrawSmallNumber((s16)(x + 0x24), (s16)(y + 0xC), 0, 0xFFFF);
    }
    UI_TextDrawString((s16)(x + 4), (s16)(y + 3), UI_TEXT_NORMAL, ENEMY_NAME_LENGTH, g_BattleEnemyBattlers[index].name);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 2), color_r, color_g, color_b);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 3), (s16)(x + 2), (s16)(y + 0x12), color_r, color_g, color_b);
    color_r -= 0x10;
    color_g -= 0x10;
    color_b -= 0x10;
    color_r = (color_r < 0) ? 0 : ((color_r < 0x100) ? color_r : 0xFF);
    color_g = (color_g < 0) ? 0 : ((color_g < 0x100) ? color_g : 0xFF);
    color_b = (color_b < 0) ? 0 : ((color_b < 0x100) ? color_b : 0xFF);
    Battle_DrawLine((s16)(x + 0x49), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 0x12), color_r, color_g, color_b);
    Battle_DrawLine((s16)(x + 2), (s16)(y + 0x12), (s16)(x + 0x49), (s16)(y + 0x12), color_r, color_g, color_b);
}

/* func_801D8AE4 */
MATCH void Battle_DrawEnemyNamePanel(s32 x, s32 y, s32 slot) {
    u8  index;
    u16 color;
    u8  r;
    u8  g;
    u8  b;
    /* FAKE: without the pin the first save at +0x04 changes from s3 to s1. */
    FAKE_REG(s32, panel_x, "s2");
    s32 panel_y;
    /* Inlining the tile coordinates changes the y base at +0x170 from s1 to s7. */
    s32 tile_y;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile_y = (s16)(y + 2);
    index  = slot - BATTLE_PARTY_CHARACTERS_COUNT;
    color  = BATTLE_PANEL_FRAME_COLOR;
    r      = PSX_COLOR_R(color) << 3;
    g      = PSX_COLOR_G(color) << 3;
    b      = PSX_COLOR_B(color) << 3;
    Battle_DrawWindowTile(x, tile_y, 8, 1);
    tile_y = y;
    Battle_DrawTile(x + 6, tile_y + 0xB, 9, 0, 0);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_ENEMY_TOP, 1);
    Battle_DrawFrameBevel(x, (y + 0x13), BATTLE_BEVEL_ENEMY_BOTTOM, 1);
    panel_x = x;
    panel_y = y;
    if (g_BattleEnemyBattlers[index].identified == 1) {
        Battle_DrawGaugeBar((s16)(x + 6), (s16)(y + 0xA), (u16)g_UIPanelCurrent->v.gauge.hp_bar,
                            (u16)g_UIPanelCurrent->flags, 1);
    } else {
        Battle_DrawSmallNumber((s16)(x + 0x24), (s16)(y + 0xC), 0, 0xFFFF);
    }
    if (Battle_IsFirstEnemyName(index) != 0) {
        UI_TextDrawString((panel_x + 4), (panel_y + 3), UI_TEXT_NORMAL, ENEMY_NAME_LENGTH,
                          (const u8*)g_BattleEnemyBattlers[index].name);
    }
    Battle_DrawPanelLine((panel_x + 2), (panel_y + 2), (panel_x + 0x49), (panel_y + 2), r, g, b);
    Battle_DrawPanelLine((panel_x + 2), (panel_y + 3), (panel_x + 2), (panel_y + 0x12), r, g, b);
    tile_y = panel_y + 2;
    Battle_DrawBlendedLine((panel_x + 0x49), tile_y, (panel_x + 0x49), (panel_y + 0x12), r, g, b);
    Battle_DrawBlendedLine((panel_x + 2), (panel_y + 0x12), (panel_x + 0x49), (panel_y + 0x12), r, g, b);
}

/* Draws a party member's battle panel: its frame, name, status glyph, HP gauges and the two rails. */
/* func_801D8DF8 */
MATCH void Battle_DrawMemberPanel(s16 x, s16 y, u8 index) {
    u16 color;
    s16 r;
    s16 g;
    s16 b;
    u8  mode;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = (color & 0x1F) * 8;
    g     = (color >> 2) & 0xF8;
    b     = (color >> 7) & 0xF8;
    Battle_DrawWindowTile((s16)(x + 4), (s16)(y + 8), 8, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 6), BATTLE_BEVEL_ENEMY_TOP, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 0x19), BATTLE_BEVEL_ENEMY_BOTTOM, 1);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Battle_DrawWindowTile(x, (s16)(y + 2), 8, 0);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_ENEMY_TOP, 0);
    Battle_DrawFrameBevel(x, (s16)(y + 0x13), BATTLE_BEVEL_ENEMY_BOTTOM, 0);
    if (g_Game.members[index].chr.status & STATUS_KO) {
        mode = 2;
    } else {
        mode = (g_Game.members[index].chr.status & STATUS_AILMENT_MASK) != 0;
    }
    UI_TextDrawString((s16)(x + 4), (s16)(y + 2), mode, CHARACTER_NAME_LENGTH, g_Game.members[index].chr.name);
    if (g_Game.members[index].chr.status & STATUS_KO) {
        mode = 2;
    } else {
        mode = (g_Game.members[index].chr.status >> 0xB) & 4;
    }
    Battle_DrawStatLabel((u16)(x + 2), (u16)(y + 0xA), 0);
    Battle_DrawSmallNumber((s16)(x + 0x14), (s16)(y + 0xC), mode, g_Game.members[index].chr.hp);
    mode = (g_Game.members[index].chr.status >> 0xD) & 2;
    TEXT_FormatLiteral(g_UITextFormatBuffer, g_BattleSlashFormat);
    UI_TextDrawGlyphString((s16)(x + 40), (s16)(y + 10), mode, g_UITextFormatBuffer);
    Battle_DrawSmallNumber((s16)(x + 0x30), (s16)(y + 0xC), mode, g_Game.members[index].chr.stats.max_hp);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 2), r, g, b);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 3), (s16)(x + 2), (s16)(y + 0x12), r, g, b);
    r -= 0x10;
    g -= 0x10;
    b -= 0x10;
    r = (r < 0) ? 0 : ((r < 0x100) ? r : 0xFF);
    g = (g < 0) ? 0 : ((g < 0x100) ? g : 0xFF);
    b = (b < 0) ? 0 : ((b < 0x100) ? b : 0xFF);
    Battle_DrawLine((s16)(x + 0x49), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 0x12), r, g, b);
    Battle_DrawLine((s16)(x + 2), (s16)(y + 0x12), (s16)(x + 0x49), (s16)(y + 0x12), r, g, b);
}

/* func_801D9304 */
MATCH void Battle_OpenPartyPanel(u8 index) {
    u8 count;

    UI_PanelOpenTask(1, 3);
    count                          = g_Battle.party_count;
    g_UIPanelTasks[1].mode         = 0;
    g_UIPanelTasks[1].state        = index;
    g_UIPanelTasks[1].v.gauge.slot = count;
    g_UIPanelTasks[1].pos.vx       = g_BattlePartyPanelX[count & BYTE_MASK];
    g_UIPanelTasks[1].pos.vy       = 0xF0;
    g_UIPanelTasks[1].v.gauge.w    = 0;
    g_UIPanelTasks[1].v.gauge.h    = 0;
}

/* func_801D9388 */
MATCH void Battle_OpenMenuPanel(u8 index) {
    UI_PanelOpenTask(2u, 3u);
    g_UIPanelTasks[2].mode   = 1u;
    g_UIPanelTasks[2].pos.vx = 0x0088u;
    g_UIPanelTasks[2].state  = index;
    g_UIPanelTasks[2].pos.vy = 0x0058u;
}

/* func_801D93E4 */
MATCH void Battle_OpenCommandLabelPanel(u8 mode) {
    UI_PanelOpenTask(3u, 3u);
    g_UIPanelTasks[3].mode  = 2u;
    g_UIPanelTasks[3].state = mode;
}

/* func_801D9428 */
MATCH void Battle_OpenEventMessagePanel(u8 index) {
    UI_PanelOpenTask(4, 3);
    g_UIPanelTasks[4].mode   = 3;
    g_UIPanelTasks[4].pos.vx = 0x7C;
    g_UIPanelTasks[4].state  = index;
    g_UIPanelTasks[4].pos.vy = 0x2A;
}

/* func_801D9484 */
MATCH void Battle_OpenPanel(void) {
    UI_PanelOpenTask(0u, 3u);
    g_UIPanelTasks[0].mode   = 6;
    g_UIPanelTasks[0].pos.vx = 0x14;
    g_UIPanelTasks[0].state  = 0;
    g_UIPanelTasks[0].pos.vy = -0x16;
}

/* Merged from battle_draw.c */
/* The battle drawing primitives: numbers, tiles, gauges and lines. */

/* func_801D94D4 */
MATCH void Battle_DrawSmallNumber(s32 x, u32 y, s32 clut_index, s32 text_value) {
    u8    index;
    u8    glyph;
    u8    digit;
    SPRT* packet;
    u16   clut;
    u16   value = text_value;

    index = 0;
    if (value == 0xFFFFu) {
        TEXT_FormatLiteral(g_UITextFormatBuffer, g_BattleColonFormat);
    } else {
        TEXT_Format(g_UITextFormatBuffer, g_BattleFormat4d, value);
    }
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    do {
        glyph = g_UITextFormatBuffer[index];
        if (glyph != ' ') {
            g_UITextFormatBuffer[index] = glyph - '0';
            packet                      = GFX_CURSOR(SPRT);
            clut                        = GetClut((clut_index & BYTE_MASK) << 4, STAGE_PALETTE_Y);
            packet->clut                = clut;
            PSX_SET_NEUTRAL_RGB(packet);
            setXY0(packet, x, y);
            digit      = g_UITextFormatBuffer[index];
            packet->v0 = 216;
            setWH(packet, 6, 5);
            packet->u0 = digit * 6u - 80u;
            SetSprt(packet);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
        }

        x += 5;
    } while (g_UITextFormatBuffer[++index] != STRING_END);
}

/* renders the formatted capture count as a row of digit sprites,
 * advancing eight pixels per glyph and skipping blanks.
 */
/* func_801D9684 */
MATCH void Battle_DrawNumber(s16 x, s16 y, u8 palette, u16 value) {
    u8    i;
    SPRT* prim;

    i = 0;
    TEXT_Format(g_UITextFormatBuffer, g_BattleFormat3d, value);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    do {
        if (g_UITextFormatBuffer[i] != ' ') {
            g_UITextFormatBuffer[i] -= '0';
            prim = GFX_CURSOR(SPRT);
            setClut(prim, palette * 16, STAGE_PALETTE_Y);
            PSX_SET_NEUTRAL_RGB(prim);
            setXY0(prim, x, y);
            setUV0(prim, (g_UITextFormatBuffer[i] * 8) - 80, 208);
            setWH(prim, 8, 8);
            SetSprt(prim);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
        }
        x += 8;
    } while (g_UITextFormatBuffer[++i] != STRING_END);
}

/* func_801D9804 */
MATCH void Battle_DrawDamageLabel(s32 x, s32 y, s32 palette, s32 label) {
    SPRT* packet;
    u16   clut;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    packet       = GFX_CURSOR(SPRT);
    clut         = GetClut((palette & BYTE_MASK) << 4, STAGE_PALETTE_Y);
    packet->clut = clut;
    PSX_SET_NEUTRAL_RGB(packet);
    setUV0(packet, ((label & BYTE_MASK) * 24 + 104), 208);
    setXY0(packet, x, y);
    setWH(packet, 24, 8);
    SetSprt(packet);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D9900 */
MATCH void Battle_DrawDimOverlay(void) {
    TILE* tile;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setWH(tile, 960, SCREEN_HEIGHT);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
    setRGB0(tile, 40, 40, 40);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801D99AC */
MATCH void Battle_DrawFadeTile(s16 x, s16 y, u8 size_index) {
    TILE* tile;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y);
    tile->w = g_BattleWindowSizes[size_index * 2];
    VIEWPORT_EXPAND_TILE(tile);
    tile->h = g_BattleWindowHeights[size_index * 2];
    setRGB0(tile, g_ScratchPad.cells.bytes[0], g_ScratchPad.cells.bytes[1], g_ScratchPad.cells.bytes[2]);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* FAKE: three word indices grow both frames from 40 to 56 bytes. A single
 * color load changes the bevel at +0x04 and the window tile at +0x6C. */
#define BATTLE_SET_WINDOW_COLOR(packet, row)                                                            \
    setRGB0(packet, PSX_COLOR_R(*FAKE_VOLATILE_PTR(u16, BATTLE_GLOBAL_BYTES_3A08 + ((row) << 5))) << 3, \
            PSX_COLOR_G(BATTLE_WINDOW_COLORS[(row) * 16]) << 3,                                         \
            PSX_COLOR_B(*(u16*)(BATTLE_GLOBAL_BYTES_3A08 + ((row) << 5))) << 3)

/* Indexing the two-dimensional table changes the first register save at +0x04 from s1 to s2. */
#define BATTLE_BEVEL_AT(offset) ((BattleFrameBevel*)((u8*)&g_BattleFrameBevels + (offset)))

/* func_801D9AB4 */
MATCH void Battle_DrawFrameBevel(s16 x, s16 y, s32 bevel_index, s32 shade) {
    POLY_F4* prim;

    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    bevel_index = (bevel_index & BYTE_MASK) * sizeof(BattleFrameBevel);
    setXY4(prim, x + BATTLE_BEVEL_AT(bevel_index)->top_left.vx, y + BATTLE_BEVEL_AT(bevel_index)->top_left.vy,
           x + BATTLE_BEVEL_AT(bevel_index)->top_right.vx, y + BATTLE_BEVEL_AT(bevel_index)->top_right.vy,
           x + BATTLE_BEVEL_AT(bevel_index)->bottom_left.vx, y + BATTLE_BEVEL_AT(bevel_index)->bottom_left.vy,
           x + BATTLE_BEVEL_AT(bevel_index)->bottom_right.vx, y + BATTLE_BEVEL_AT(bevel_index)->bottom_right.vy);
    shade &= BYTE_MASK;
    BATTLE_SET_WINDOW_COLOR(prim, LOB(g_SaveData.window_style) * 2 + shade);
    SetSemiTrans(prim, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
}

/* func_801D9C80 */
MATCH void Battle_DrawWindowTile(s16 x, s16 y, u8 template_index, u8 shade) {
    TILE* tile;

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y);
    setWH(tile, g_BattleWindowSizes[template_index * 2], g_BattleWindowHeights[template_index * 2]);
    BATTLE_SET_WINDOW_COLOR(tile, LOB(g_SaveData.window_style) * 2 + shade);
    SetSemiTrans(tile, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801D9DBC */
MATCH void Battle_DrawTile(s16 x, s16 y, u8 template_index, u16 packed_color, u8 semi_trans) {
    TILE* tile;
    u16   color;
    u16   height;

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y);
    tile->w = g_BattleWindowSizes[template_index * 2];
    VIEWPORT_EXPAND_TILE(tile);
    color  = packed_color;
    height = g_BattleWindowHeights[template_index * 2];
    setRGB0(tile, (color >> 7) & 0xF8, (color >> 2) & 0xF8, PSX_COLOR_R(packed_color) * 8);
    tile->h = height;
    SetSemiTrans(tile, semi_trans);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* Draws a battle gauge bar 7 high: the body stretched over its width, lit or dim by the flag, then its end cap. */
/* func_801D9E9C */
MATCH void Battle_DrawGaugeBar(s32 x, s32 y, s32 width, s32 cap_width, u8 variant) {
    POLY_FT4* poly;
    s32       flag;

    poly = GFX_CURSOR(POLY_FT4);
    flag = variant;
    SetPolyFT4(poly);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    if (flag == 0) {
        poly->clut = GetClut(0xE0, STAGE_PALETTE_Y);
    } else {
        poly->clut = GetClut(0xB0, STAGE_PALETTE_Y);
    }
    PSX_SET_NEUTRAL_RGB(poly);
    setXYWH(poly, x, y, width & BYTE_MASK, 7);
    if (flag == 0) {
        setUVWH(poly, 0x90, 0xD8, 7, 7);
    } else {
        setUVWH(poly, 0x80, 0xD8, 7, 7);
    }
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));

    poly = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    poly->clut  = GetClut(0xB0, STAGE_PALETTE_Y);
    PSX_SET_NEUTRAL_RGB(poly);
    setXYWH(poly, x + (width & BYTE_MASK), y, (u8)cap_width, 7);
    setUVWH(poly, 0x98, 0xD8, 7, 7);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801DA078 */
MATCH void Battle_DrawStatLabel(s32 x, s32 y, s32 label) {
    SPRT* sprite;
    s32   texture_u;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    texture_u = (label & BYTE_MASK) << 4;
    sprite    = GFX_CURSOR(SPRT);
    setWH(sprite, 16, 8);
    sprite->clut = STAGE_PALETTE_CLUT;
    PSX_SET_NEUTRAL_RGB(sprite);
    sprite->v0 = 216;
    sprite->u0 = texture_u;
    setXY0(sprite, x, y);
    SetSprt(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* Queues a 4x4 tile sprite at the origin, textured from the tile table and tinted by the palette row. */
/* func_801DA14C */
MATCH static void Battle_DrawTileSprite(s32 origin_x, s32 origin_y, s32 tile_offset, s32 clut_index) {
    s32       x;
    s32       y;
    s16       start_y;
    s16       start_x;
    s32       v_delta;
    s32       palette_offset;
    s32       palette_index;
    POLY_FT4* prim;

    prim           = GFX_CURSOR(POLY_FT4);
    x              = origin_x;
    y              = origin_y;
    palette_offset = tile_offset;
    palette_index  = clut_index;
    SetPolyFT4(prim);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    palette_index &= BYTE_MASK;
    setClut(prim, ((s8)g_SaveData.window_style * 2 + palette_index) * 16, STAGE_PALETTE_Y + 1);
    start_x = x;
    PSX_SET_NEUTRAL_RGB(prim);
    start_y = y;
    x += 4;
    y += 4;
    palette_offset &= BYTE_MASK;
    palette_offset *= 4;
    setXY4(prim, start_x, start_y, x, start_y, start_x, y, x, y);
    v_delta = palette_index * 8;
    setUV0(prim, g_BattleCornerTileUVs[palette_offset], (g_BattleCornerTileVs[palette_offset] - v_delta));
    prim->u1 = (g_BattleCornerTileUVs[palette_offset] + g_BattleCornerTileDUs[palette_offset]);
    prim->v1 = (g_BattleCornerTileVs[palette_offset] - v_delta);
    prim->u2 = g_BattleCornerTileUVs[palette_offset];
    prim->v2 = (g_BattleCornerTileDVs[palette_offset] + (g_BattleCornerTileVs[palette_offset] - v_delta));
    prim->u3 = (g_BattleCornerTileUVs[palette_offset] + g_BattleCornerTileDUs[palette_offset]);
    prim->v3 = (g_BattleCornerTileDVs[palette_offset] + (g_BattleCornerTileVs[palette_offset] - v_delta));
    SetSemiTrans(prim, palette_index);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801DA328 */
MATCH static void Battle_DrawGlyph(s16 x, s16 y, u8 u, u8 v, u8 clut_x) {
    SPRT* sprite;
    u16   clut;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    clut = clut_x;
    clut &= 0x3F;
    sprite = GFX_CURSOR(SPRT);
    setWH(sprite, 8, 8);
    sprite->clut = STAGE_PALETTE_CLUT | clut;
    PSX_SET_NEUTRAL_RGB(sprite);
    sprite->v0 = v;
    sprite->u0 = u;
    setXY0(sprite, x, y);
    SetSprt(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801DA408 */
MATCH void Battle_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* prim;

    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    setRGB0(prim, r, g, b);
    setXY2(prim, x0, y0, x1, y1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801DA4B4 */
MATCH void Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* prim;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    setRGB0(prim, r, g, b);
    setXY0(prim, x0, y0);
    prim->x1 = x1;
    prim->y1 = y1;
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801DA5A8 */
MATCH void Battle_DrawPanelLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* prim;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    setRGB0(prim, r, g, b);
    setXY0(prim, x0, y0);
    prim->x1 = x1;
    prim->y1 = y1;
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801DA69C */
MATCH u8 Battle_IsFirstEnemyName(u32 enemy_index) {
    s8 owner_index;
    s8 scan_index;
    u8 slot_type;

    enemy_index &= BYTE_MASK;
    slot_type   = g_BattleEnemyBattlers[enemy_index].enemy_id.byte.type;
    owner_index = 7;
    while (owner_index >= 0) {
        if (g_BattleOwners[owner_index + 5].type == enemy_index + 3u) {
            break;
        }
        owner_index -= 1;
    }

    for (scan_index = 7; scan_index > owner_index; scan_index--) {
        u8 ui_mode;
        u8 ui_type;

        ui_mode = g_UIPanelTasks[scan_index + 5].state;
        if (ui_mode == 2u) {
            continue;
        }
        if (ui_mode == 3u) {
            continue;
        }
        ui_type = g_BattleOwners[scan_index + 5].type;
        if (ENEMY_COMBATANT(ui_type).enemy_id.byte.type == slot_type) {
            return false;
        }
    }

    return true;
}

/* Orders the live party members by agility and rebuilds the command row list
 * from the surviving ones, after sizing the enemy side. */
/* func_801DA7D4 */
MATCH void Battle_BuildCommandOrder(void) {
    BattleRank entries[BATTLE_PARTY_CHARACTERS_COUNT];
    BattleRank held;
    u8         n;
    u16        total;
    u8         i;
    u8         count;
    u16        agility;
    u16        maximum;

    total   = 0;
    maximum = 0;
    for (i = BATTLE_PARTY_CHARACTERS_COUNT; i < COMBATANT_COUNT; i++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (ENEMY_COMBATANT(i).turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(i)) {
                agility = ENEMY_COMBATANT(i).stats.agility;
                total += agility;
                if (maximum < agility) {
                    maximum = agility;
                }
            }
        }
    }
    for (n = (u8)total >> 8, i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_Game.members[i].u.turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerCommand(i)) {
                entries[n].value = g_Game.members[i].chr.stats.agility;
                entries[n].index = i;
                n++;
            }
        }
    }
    count = n;
    if (count >= 2) {
        for (n = 0; n < count - 1; n++) {
            for (i = n + 1; i < count; i++) {
                if (entries[n].value < entries[i].value) {
                    held       = entries[n];
                    entries[n] = entries[i];
                    entries[i] = held;
                }
            }
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        g_Battle.command_order[i] = GAME_NONE;
    }
    g_Battle.command_count = 0;
    for (i = 0; i < count; i++) {
        if (Battle_CanBattlerCommand((u8)entries[i].index)) {
            g_Battle.command_order[(s8)g_Battle.command_count] = entries[i].index;
            g_Battle.command_count++;
        }
    }
}

/* Merged from battle_turn_order.c */
/* The turn order: who can act, the order of a round and the target stepping. */

static u32 Battle_FindLevelThreshold(u8 compare_value, u32 side);
static u8  Battle_IsBattlerAble(u32 battler_index);
static u8  Battle_IsPartyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold);
static u8  Battle_IsEnemyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold);

/* func_801DAAE4 */
MATCH void Battle_BuildTurnOrder(void) {
    BattleRank held;
    u16        total;
    u16        maximum;
    u16        agility;
    u8         index;
    u8         count;
    u8         rank;
    u8         enemy_rank;
    s32        mode;
    u8*        ability_mode;

    HOOK_FUNC_VOID(HOOK_FUNC_BATTLE_BUILD_TURN_ORDER);
    total   = 0;
    maximum = 0;
    for (count = 0; count < PARTY_SLOT_COUNT; count++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_Game.members[count].u.turn.action_flags.volatile_value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(count)) {
                agility = g_Game.members[count].chr.stats.agility;
                total += agility;
                if (maximum < agility) {
                    maximum = agility;
                }
            }
        }
    }

    for (count = (u8)total >> 8, index = 0; index < PARTY_SLOT_COUNT; index++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_Game.members[index].u.turn.action_flags.volatile_value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(index)) {
                g_BattleTurnRanks[count].index = index;
                g_BattleTurnRanks[count].value = 0;
                if (g_Game.members[index].u.turn.command.type == BATTLE_COMMAND_ABILITY) {
                    ability_mode = (u8*)&g_Abilities[g_Game.members[index].u.turn.command.id].type;
                    mode         = *ability_mode;
                    switch (mode) {
                        case 0:
                            g_BattleTurnRanks[count].value = 4;
                            break;
                        case 1:
                        case 3:
                            g_BattleTurnRanks[count].value = 2;
                            break;
                    }
                }
                if (g_Game.members[index].u.turn.command.type == BATTLE_COMMAND_ITEM) {
                    g_BattleTurnRanks[count].value = 1;
                }
                rank = Battle_FindLevelThreshold(g_Game.members[index].chr.level, 1);
                g_BattleTurnRanks[count].value =
                    (s16)(g_BattleTurnRanks[count].value * g_BattleTurnPriorityMultipliers[rank]) / PERCENT_FULL;
                g_BattleTurnRanks[count].value += g_Game.members[index].chr.stats.agility;
                HOOK_UPDATE(HOOK_TURN_SPEED, g_BattleTurnRanks[count].value, index);
                count++;
            }
        }
    }

    for (index = 3; index < 11; index++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_BattleEnemyBattlers[index - 3].turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(index)) {
                enemy_rank                     = Battle_FindLevelThreshold(g_BattleEnemyBattlers[index - 3].level, 0);
                g_BattleTurnRanks[count].value = g_BattleEnemyBattlers[index - 3].stats.agility +
                                                 g_BattleEnemyAgilityRolls[enemy_rank][RANDOM_MASK(0xF)];
                g_BattleTurnRanks[count].index = index;
                HOOK_UPDATE(HOOK_TURN_SPEED, g_BattleTurnRanks[count].value, index);
                count++;
            }
        }
    }

    g_Battle.turn_count = count;
    if (count >= 2) {
        for (index = 0; index < g_Battle.turn_count - 1; index++) {
            for (count = index + 1; count < g_Battle.turn_count; count++) {
                if (g_BattleTurnRanks[index].value < g_BattleTurnRanks[count].value) {
                    held                     = g_BattleTurnRanks[index];
                    g_BattleTurnRanks[index] = g_BattleTurnRanks[count];
                    g_BattleTurnRanks[count] = held;
                }
            }
        }
    }

    for (count = 0; count < 11; count++) {
        g_Battle.turn_order[count] = GAME_NONE;
    }
    for (count = 0; count < g_Battle.turn_count; count++) {
        g_Battle.turn_order[count] = g_BattleTurnRanks[count].index;
    }
    g_Battle.turn_cursor = 0;
}

/* computes average/max thresholds for eligible enemy and local
 * battlers, then marks the battlers that pass each threshold pair with the
 * shared `0x8000` state bit.
 */
/* func_801DB058 */
MATCH u8 Battle_FlagPreemptiveTurns(void) {
    u16 local_hits;
    u16 total;
    u16 maximum;
    u8  count;
    u32 index;

    HOOK_FUNC(HOOK_FUNC_BATTLE_FLAG_PREEMPTIVE_TURNS, u8);
    local_hits = 0u;
    total      = 0u;
    maximum    = 0u;
    count      = 0u;
    index      = 3u;
    while ((u8)index < 11u) {
        if (Battle_IsBattlerAble((u8)index) != 0u) {
            u32 slot;
            u16 value;

            slot  = (u8)index - 3u;
            value = g_BattleEnemyBattlers[slot].stats.agility;
            total += value;
            CLAMP_MIN(maximum, value);
            count += 1u;
        }
        index += 1u;
    }

    if (total != 0u) {
        total = Seam_SafeDivU32(total, count);
    }

    count = 0u;
    index = 0u;
    while ((u8)index < 3u) {
        if ((Battle_CanBattlerAct((u8)index) != 0u) &&
            (HOOK_VALUE(HOOK_PREEMPTIVE_TURN, Battle_IsPartyAgilityHigh((u8)index, total, maximum), index) != 0u)) {
            g_Game.members[(u8)index].u.turn.action_flags.value |= BATTLER_ACTION_PREEMPTIVE_TURN;
            count += 1u;
        }
        index += 1u;
    }

    if (count != 0u) {
        local_hits += 1u;
    }

    total   = 0u;
    maximum = 0u;
    count   = 0u;
    index   = 0u;
    while ((u8)index < 3u) {
        if (Battle_IsBattlerAble((u8)index) != 0u) {
            u16 value;

            value = g_Game.members[(u8)index].chr.stats.agility;
            total += value;
            CLAMP_MIN(maximum, value);
            count += 1u;
        }
        index += 1u;
    }

    if (total != 0u) {
        total = Seam_SafeDivU32(total, count);
    }

    index = 3u;
    while ((u8)index < 11u) {
        if ((Battle_CanBattlerAct((u8)index) != 0u) &&
            (HOOK_VALUE(HOOK_PREEMPTIVE_TURN, Battle_IsEnemyAgilityHigh((u8)index, total, maximum), index) != 0u)) {
            u32 slot;

            slot = (u8)index - 3u;
            g_BattleEnemyBattlers[slot].turn.action_flags.value |= BATTLER_ACTION_PREEMPTIVE_TURN;
        }
        index += 1u;
    }

    return local_hits;
}

/* func_801DB2F8 */
MATCH static u8 Battle_IsBattlerAble(u32 battler_index) {
    u32 index;
    u32 subindex;
    u32 offset;

    index = battler_index & BYTE_MASK;
    if (index < 3u) {
        offset = index * sizeof(PartyMember);
        if (!ACTOR_IN_USE(g_Game.members[index])) {
            return false;
        }
        if (HAS_STATUS(g_Game.members[index], 0x4944u)) {
            return false;
        }
    } else {
        subindex = (battler_index - 3u) & BYTE_MASK;
        offset   = subindex * sizeof(EnemyBattler);
        if ((g_BattleEnemyBattlers[subindex].header.flags & 0x1u) == 0u) {
            return false;
        }
        if ((g_BattleEnemyBattlers[subindex].status &
             (STATUS_PARALYZED | STATUS_SLEEPING | STATUS_PETRIFIED | STATUS_KO)) != 0u) {
            return false;
        }
    }
    return true;
}

/* func_801DB3A0 */
MATCH static u8 Battle_IsPartyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold) {
    s32 threshold;

    threshold = average_threshold & HALF_MASK;
    battler_index &= BYTE_MASK;
    if ((threshold << 1) <= g_Game.members[battler_index].chr.stats.agility) {
        if (g_Game.members[battler_index].chr.stats.agility >= (max_threshold & HALF_MASK)) {
            return 1;
        }
    }
    return 0;
}

/* func_801DB3E4 */
MATCH static u8 Battle_IsEnemyAgilityHigh(u32 battler_index, u32 average_threshold, u32 max_threshold) {
    s32 threshold;

    threshold     = average_threshold & HALF_MASK;
    battler_index = (battler_index & BYTE_MASK) - 3u;
    if ((threshold << 1) <= g_BattleEnemyBattlers[battler_index].stats.agility) {
        if (g_BattleEnemyBattlers[battler_index].stats.agility >= (max_threshold & HALF_MASK)) {
            return 1;
        }
    }
    return 0;
}

/* func_801DB434 */
MATCH static u32 Battle_FindLevelThreshold(u8 compare_value, u32 side) {
    const volatile u8* base;
    const volatile u8* thresholds;
    u8                 index;

    index = 0u;
    side &= BYTE_MASK;
    base       = g_BattleLevelThresholds;
    thresholds = base + side * BATTLE_LEVEL_THRESHOLD_COUNT;
    while (index < BATTLE_LEVEL_THRESHOLD_COUNT) {
        if (compare_value < thresholds[index]) {
            return index;
        }
        index += 1u;
    }
    return BATTLE_LEVEL_THRESHOLD_COUNT PORT(-1u);
}

/* clears one local/enemy ranking scratch set across all battlers.
 */
/* func_801DB494 */
MATCH void Battle_ClearTurnRecords(void) {
    u8 index;

    index = 0u;
    while (index < 3u) {
        g_Game.members[index].u.turn.command.type       = BATTLE_COMMAND_EXAMINE;
        g_Game.members[index].u.turn.damage_flags.value = 0u;
        index += 1u;
    }

    index = 0u;
    while (index < 8u) {
        g_BattleEnemyBattlers[index].turn.command.type       = BATTLE_COMMAND_EXAMINE;
        g_BattleEnemyBattlers[index].turn.damage_flags.value = 0u;
        index += 1u;
    }
}

/* func_801DB524 */
MATCH u8 Battle_SlotIsBlocked(u32 slot) {
    u32 index;
    u32 subindex;
    u32 offset;

    index = slot & BYTE_MASK;
    if (index < 3u) {
        offset = index * sizeof(PartyMember);
        if ((g_Game.members[index].header.flags & PARTY_MEMBER_FLAG_OCCUPIED) == 0) {
            return true;
        }
        if (HAS_STATUS(g_Game.members[index], STATUS_KO)) {
            return true;
        }
    } else {
        subindex = (slot - 3u) & BYTE_MASK;
        offset   = subindex * sizeof(EnemyBattler);
        if ((g_BattleEnemyBattlers[subindex].header.flags & 0x1u) == 0u) {
            return true;
        }
        if ((g_BattleEnemyBattlers[subindex].status & STATUS_KO) != 0u) {
            return true;
        }
    }
    return false;
}

/* func_801DB5CC */
MATCH u32 Battle_TargetNext(u32 start_slot) {
    u8 i;
    u8 slot;

    if ((u8)start_slot < 3) {
        i = start_slot;
        do {
            slot = i;
            if (Battle_SlotIsBlocked(slot) == 0) {
                return slot;
            }
            i++;
        } while (i < 3);
        for (i = 0; i < (u8)start_slot; i++) {
            slot = i;
            if (Battle_SlotIsBlocked(slot) == 0) {
                return slot;
            }
        }
    } else {
        i = start_slot;
        if ((u8)start_slot < 11) {
            do {
                slot = i;
                if (Battle_SlotIsBlocked(slot) == 0) {
                    return slot;
                }
                i++;
            } while (i < 11);
        }
        for (i = 3; i < (u8)start_slot; i++) {
            slot = i;
            if (Battle_SlotIsBlocked(slot) == 0) {
                return slot;
            }
        }
    }
    return 0xFF;
}

/* func_801DB6F4 */
MATCH u8 Battle_TargetPrev(u8 slot) {
    s8 index;
    s8 wrap;
    u8 candidate;

    if (BATTLER_IS_PLAYER(slot)) {
        for (index = slot; index >= 0; index--) {
            candidate = index;
            if (!Battle_SlotIsBlocked(candidate)) {
                return candidate;
            }
        }
        wrap = slot;
        for (index = 2; wrap < index; index--) {
            candidate = index;
            if (!Battle_SlotIsBlocked(candidate)) {
                return candidate;
            }
        }
        return 0xFF;
    }
    for (index = slot; index >= 3; index--) {
        candidate = index;
        if (!Battle_SlotIsBlocked(candidate)) {
            return candidate;
        }
    }
    wrap = slot;
    for (index = 10; wrap < index; index--) {
        candidate = index;
        if (!Battle_SlotIsBlocked(candidate)) {
            return candidate;
        }
    }
    return 0xFF;
}

/* reports whether one battler slot is selectable: checks its group (local below three, enemy otherwise)
 * against that group's flag byte, gate halfword and stage word, and accepts only when the selection byte is neither
 * the slot's own group nor 3.
 */
/* func_801DB844 */
MATCH u8 Battle_CanBattlerCommand(u32 battler_index) {
    u8  index;
    u32 offset;
    u8  group;

    index = battler_index & BYTE_MASK;
    if (index < 3u) {
        offset = index * sizeof(PartyMember);
        if (!ACTOR_IN_USE(g_Game.members[index])) {
            return false;
        }
        if (HAS_STATUS(g_Game.members[index], 0x4964u)) {
            return false;
        }
        if (g_Battle.action_lock != 0u &&
            (g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u) {
            return false;
        }
        if ((g_Game.members[index].u.turn.action_flags.value &
             (BATTLER_ACTION_DRAGON_FORM_QUEUED | BATTLER_ACTION_CHARGING | BATTLER_ACTION_DRAGON_FORM_BERSERK)) !=
            0u) {
            return false;
        }
        group = 2u;
        if (g_Battle.outcome.surprise != group && g_Battle.outcome.surprise != 3u) {
            return true;
        }
    } else {
        index  = (battler_index - 3u) & BYTE_MASK;
        offset = index * sizeof(EnemyBattler);
        if ((g_BattleEnemyBattlers[index].header.flags & 0x1u) == 0u) {
            return false;
        }
        if ((g_BattleEnemyBattlers[index].status &
             (STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING | STATUS_PETRIFIED | STATUS_KO)) != 0u) {
            return false;
        }
        if (g_Battle.action_lock != 0u &&
            (g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u) {
            return false;
        }
        if ((g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_CHARGING) != 0u) {
            return false;
        }
        group = 1u;
        if (g_Battle.outcome.surprise != group && g_Battle.outcome.surprise != 3u) {
            return true;
        }
    }
    return false;
}

/* reports whether battler_index's work record (local below 3, enemy otherwise) is available and not
 * suppressed and the mode byte equals neither the record's own mode (2 local, 1 enemy) nor 3. FAKE: the mode byte is
 * copied per arm into a word temporary: each arm re-reads the global and hands the value plus the arm's mode constant
 * to one shared comparison, which keeps the re-read in the arm and the constant in a register at the merged tail.
 */
/* func_801DB9E4 */
MATCH u8 Battle_CanBattlerAct(u32 battler_index) {
    u8  index;
    u8  mode;
    u32 value;

    index = battler_index;
    if (index < 3u) {
        if (ACTOR_IN_USE(g_Game.members[index]) && !HAS_STATUS(g_Game.members[index], 0x4944u) &&
            (g_Battle.action_lock == 0u ||
             (g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) != 0u)) {
            value = g_Battle.outcome.surprise;
            mode  = 2u;
        } else {
            return false;
        }
    } else {
        index = (battler_index - 3u);
        if ((g_BattleEnemyBattlers[index].header.flags & 0x1u) != 0u &&
            (g_BattleEnemyBattlers[index].status &
             (STATUS_PARALYZED | STATUS_SLEEPING | STATUS_PETRIFIED | STATUS_KO)) == 0u &&
            (g_Battle.action_lock == 0u ||
             (g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) != 0u)) {
            value = g_Battle.outcome.surprise;
            mode  = 1u;
        } else {
            return false;
        }
    }
    if (value == mode || value == 3u) {
        return false;
    }
    return true;
}

/* func_801DBB20 */
MATCH static PartyMember* Battle_FindPartyMember(u8 selector) {
    u8 i;

    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (g_Game.members[i].chr.character_id == selector) {
            return &g_Game.members[i];
        }
    }

    return NULL;
}

/* Merged from battle_damage.c */
/* The damage rules: hit rolls, base damage, defense, scaling and poison damage. */

static u32 Battle_RollBaseDamage(u8 attacker_slot, u8 target_slot, u8 skip_reduction);
static u32 Battle_RollHitOnParty(s16 damage, u32 battler_index, u32 target_index);
static u32 Battle_RollHitOnEnemy(s16 damage, u8 attacker, u8 target);
static u32 Battle_CalcPartyDefense(void);
static u32 Battle_ScaleDamage(u32 unused, u8 battler_index, s32 damage_value);

/* func_801DBB78 */
MATCH u32 Battle_ApplyDamage(u8 attacker_slot, u8 target_slot) {
    s32 damage;

    if (BATTLER_IS_PLAYER(target_slot)) {
        g_Game.members[target_slot].u.turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
    } else {
        ENEMY_COMBATANT(target_slot).turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
    }
    damage = Battle_CalcDamage(attacker_slot, target_slot, BATTLE_ELEMENT_FROM_WEAPON);
    if (BATTLER_IS_PLAYER(target_slot)) {
        if (g_Game.members[target_slot].u.turn.damage_flags.value & BATTLER_DAMAGE_HURT_REACTION) {
            damage = g_Game.members[target_slot].chr.hp;
            Battle_QueueEvent(1, 0, 0, 30, s_BattleActionNames[9]);
            g_BattleMessageState = 1;
            g_Game.members[target_slot].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_HURT_REACTION;
        }
        if (damage > 0) {
            if (damage < g_Game.members[target_slot].chr.hp) {
                g_Game.members[target_slot].chr.hp -= damage;
            } else {
                if (damage - g_Game.members[target_slot].chr.hp < g_Game.members[target_slot].chr.willpower) {
                    if (!(g_Game.members[target_slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) &&
                        !(g_Game.members[target_slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                        g_Game.members[target_slot].u.turn.damage_flags.value |= BATTLER_DAMAGE_WILLPOWER_SURVIVED;
                    }
                }
                g_Game.members[target_slot].chr.hp = 0;
            }
        } else if (g_Game.members[target_slot].chr.hp - damage < g_Game.members[target_slot].chr.stats.max_hp) {
            g_Game.members[target_slot].chr.hp -= damage;
        } else {
            g_Game.members[target_slot].chr.hp = g_Game.members[target_slot].chr.stats.max_hp;
            g_Game.members[target_slot].u.turn.target_flags |= BATTLE_HIT_HP_MAX;
        }
    } else if (ENEMY_COMBATANT(target_slot).hp != 65535) {
        if ((ENEMY_COMBATANT(target_slot).turn.damage_flags.value & BATTLER_DAMAGE_HURT_REACTION) &&
            ENEMY_COMBATANT(target_slot).hp <= 32767) {
            damage = ENEMY_COMBATANT(target_slot).hp;
            Battle_QueueEvent(1, 0, 0, 30, s_BattleActionNames[9]);
            g_BattleMessageState = 1;
            ENEMY_COMBATANT(target_slot).turn.damage_flags.value &= ~BATTLER_DAMAGE_HURT_REACTION;
        }
        if (damage > 0) {
            if (damage < ENEMY_COMBATANT(target_slot).hp) {
                ENEMY_COMBATANT(target_slot).hp -= damage;
            } else {
                ENEMY_COMBATANT(target_slot).hp = 0;
            }
        } else if (ENEMY_COMBATANT(target_slot).hp - damage < ENEMY_COMBATANT(target_slot).stats.max_hp) {
            ENEMY_COMBATANT(target_slot).hp -= damage;
        } else {
            ENEMY_COMBATANT(target_slot).hp = ENEMY_COMBATANT(target_slot).stats.max_hp;
            ENEMY_COMBATANT(target_slot).turn.target_flags |= BATTLE_HIT_HP_MAX;
        }
    }
    if (attacker_slot < 3 && g_Game.members[attacker_slot].character_index == 5 && damage != 0) {
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_SLEEP_SHELLS &&
            !Battle_RollStatusHit(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_SLEEPING);
        }
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_FLASH_SHELLS &&
            !Battle_RollStatusHit(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_BLIND);
        }
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_GAS_SHELLS &&
            !Battle_RollStatusHit(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_CONFUSED);
        }
    }
    return (s16)damage;
}

/* computes one hit's damage: the element id defaults to the attacker's weapon,
 * then the weapon-vs-enemy-type doubling, status reactions, the random spread and the
 * +/-9999 clamp.
 */
/* func_801DC044 */
MATCH s16 Battle_CalcDamage(u8 attacker_slot, u8 target_slot, u16 element_id) {
    DamageSpread spread;
    s16          damage;
    u16          status;
    u8           flags;
    u16*         power;

    HOOK_FUNC(HOOK_FUNC_BATTLE_CALC_DAMAGE, s16, attacker_slot, target_slot, element_id);
    spread = g_BattleDamageSpread;
    if (element_id == BATTLE_ELEMENT_FROM_WEAPON) {
        if (BATTLER_IS_PLAYER(attacker_slot)) {
            g_ScratchPad.cells.halves[0] = g_Weapons[g_Game.members[attacker_slot].chr.equip.weapon].element;
        } else {
            g_ScratchPad.cells.halves[0] = 0;
        }
    } else {
        g_ScratchPad.cells.halves[0] = element_id;
    }
    if (BATTLER_IS_PLAYER(attacker_slot)) {
        if (g_Game.members[attacker_slot].u.turn.action_flags.value & BATTLER_ACTION_POWER_BOOST) {
            power = &g_BattleCalcStats[1].power;
            *power += (*power * g_Game.members[attacker_slot].focus_counter) >> 1;
            g_Game.members[attacker_slot].focus_counter = 0;
            g_Game.members[attacker_slot].u.turn.action_flags.value &= ~BATTLER_ACTION_POWER_BOOST;
        }
    } else if (ENEMY_COMBATANT(attacker_slot).turn.action_flags.value & BATTLER_ACTION_POWER_BOOST) {
        power  = &g_BattleCalcStats[1].power;
        *power = HOOK_SELECT((*power * ENEMY_COMBATANT(attacker_slot).focus_counter) >> 1,
                             HOOK_FIX(HOOK_FIX_ENEMY_FOCUS_STACK)
                                 ? *power + ((*power * ENEMY_COMBATANT(attacker_slot).focus_counter) >> 1)
                                 : (*power * ENEMY_COMBATANT(attacker_slot).focus_counter) >> 1);
        ENEMY_COMBATANT(attacker_slot).focus_counter = 0;
        ENEMY_COMBATANT(attacker_slot).turn.action_flags.value &= ~BATTLER_ACTION_POWER_BOOST;
    }
    damage = Battle_RollBaseDamage(attacker_slot, target_slot, 0);
    if (BATTLER_IS_PLAYER(attacker_slot) && !BATTLER_IS_PLAYER(target_slot)) {
        if ((g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DEMONSBANE ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_HOLY_AVENGER ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_ARIES_SPEAR) &&
            ENEMY_COMBATANT(target_slot).enemy_id.byte.family == ENEMY_FAMILY_DEMON) {
            damage *= 2;
        }
        if ((g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGON_BLADE ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGON_SPEAR ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGONFANG) &&
            ENEMY_COMBATANT(target_slot).enemy_id.byte.family == ENEMY_FAMILY_DRAGON) {
            damage *= 2;
        }
    }
    if (BATTLER_IS_PLAYER(target_slot)) {
        status = g_Game.members[target_slot].chr.status;
        flags  = g_Game.members[target_slot].u.turn.damage_flags.value;
    } else {
        status = ENEMY_COMBATANT(target_slot).status;
        flags  = ENEMY_COMBATANT(target_slot).turn.damage_flags.value;
    }
    if (status & (STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING)) {
        if (status & STATUS_SLEEPING) {
            g_Battle.wake_cure_flags |= STATUS_SLEEPING;
            if (BATTLER_IS_PLAYER(target_slot)) {
                Battle_CureStatus(g_Game.members[target_slot].slot, STATUS_SLEEPING);
                g_Game.members[target_slot].u.turn.counter = 0;
            } else {
                Battle_CureStatus(ENEMY_COMBATANT(target_slot).slot, STATUS_SLEEPING);
                ENEMY_COMBATANT(target_slot).turn.counter = 0;
            }
            if (damage == 0) {
                damage = 1;
            }
        }
        if (status & STATUS_CONFUSED) {
            g_Battle.wake_cure_flags |= STATUS_CONFUSED;
            if (BATTLER_IS_PLAYER(target_slot)) {
                Battle_CureStatus(g_Game.members[target_slot].slot, STATUS_CONFUSED);
                g_Game.members[target_slot].u.turn.counter = 0;
            } else {
                Battle_CureStatus(ENEMY_COMBATANT(target_slot).slot, STATUS_CONFUSED);
                ENEMY_COMBATANT(target_slot).turn.counter = 0;
            }
            if (damage == 0) {
                damage = 1;
            }
        }
        if ((status & STATUS_PARALYZED) && damage == 0) {
            damage = 1;
        }
    } else if (BATTLER_IS_PLAYER(target_slot)) {
        damage = Battle_RollHitOnParty(damage, attacker_slot, target_slot);
    } else {
        damage = Battle_RollHitOnEnemy(damage, attacker_slot, target_slot);
    }
    if (flags & 0x2) {
        damage = (damage * spread.percent[RANDOM_MOD(8)]) / PERCENT_FULL;
    }
    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        damage = damage * 2 + (s16)Battle_RollBaseDamage(attacker_slot, target_slot, 1) / 4;
    }
    if (BATTLER_IS_PLAYER(target_slot) && g_SaveData.party.formation == 2) {
        damage -= damage >> 2;
    }
    if (status & STATUS_POISONED) {
        damage -= damage >> 2;
    }
    if ((status & (STATUS_CONFUSED | STATUS_SLEEPING)) && damage == 0) {
        damage = 1;
    }
    if ((g_Battle.flags & BATTLE_STATE_CRITICAL) && damage == 0) {
        damage = 1;
    }
    if (BATTLER_IS_PLAYER(target_slot)) {
        if (g_Game.members[target_slot].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            damage = 0;
        }
    } else if (ENEMY_COMBATANT(target_slot).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
        damage = 0;
    }
    damage = HOOK_VALUE(HOOK_DAMAGE, damage, attacker_slot, target_slot, element_id);
    if (damage >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)) + 1) {
        damage = HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999));
    }
    CLAMP_MIN(damage, -HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)));
    return Seam_ClampS16(damage, -32767, 32767);
}

/* func_801DC73C */
MATCH static u32 Battle_RollHitOnParty(s16 damage, u32 battler_index, u32 target_index) {
    u16 blind;
    /* Using target_index directly saves a2 instead of a0 at +0x10. */
    u32 index = target_index;
    s32 threshold;

    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        return damage;
    }

    battler_index &= BYTE_MASK;
    if (BATTLER_IS_PLAYER(battler_index)) {
        blind = g_Game.members[battler_index].chr.status & STATUS_BLIND;
    test_blind:
        /* Retail jumps back here from the enemy load. Joining the tests changes beqz to bnez at +0x78. */
        if (!blind) {
            goto evasion;
        }
        if (!RANDOM_MASK(2)) {
            goto evasion;
        }
        goto miss;
    } else {
        blind = ENEMY_COMBATANT(battler_index).status & STATUS_BLIND;
        goto test_blind;
    }

evasion:
    threshold = HOOK_VALUE(HOOK_HIT_CHANCE, g_BattleCalcStats[0].evasion, battler_index, index & BYTE_MASK, 1);
    if (threshold < RANDOM_PERCENT()) {
        return damage;
    }

miss:
    g_Game.members[index & BYTE_MASK].u.turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
    return 0u;
}

/* lets the damage through, or blocks it and clears bit 0x10 of the target's flags,
 * by the attacker's status 0x8 roll, the target's 0x4 roll and the battler's accuracy roll.
 */
/* func_801DC894 */
MATCH static u32 Battle_RollHitOnEnemy(s16 damage, u8 attacker, u8 target) {
    u8 threshold;

    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        return damage;
    }
    if (BATTLER_IS_PLAYER(attacker)) {
        if (HAS_STATUS(g_Game.members[attacker], STATUS_BLIND) && RANDOM_MASK(2)) {
            ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
            return 0;
        }
    } else if ((ENEMY_COMBATANT(attacker).status & STATUS_BLIND) && RANDOM_MASK(2)) {
        ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
        return 0;
    }
    if (attacker < 3 && (g_Game.members[attacker].u.turn.action_flags.value & BATTLER_ACTION_ALWAYS_HITS)) {
        return damage;
    }
    if ((ENEMY_COMBATANT(target).event_flags & ENEMY_EVENT_EVADE) && (RANDOM_MASK(2))) {
        ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
        return 0;
    }
    if (!BATTLER_IS_PLAYER(attacker)) {
        return damage;
    }
    threshold = HOOK_VALUE(HOOK_HIT_CHANCE, g_BattleCalcStats[1].accuracy, attacker, target, 0);
    if (RANDOM_PERCENT() < threshold) {
        return damage;
    }
    ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
    return 0;
}

/* func_801DCAD8 */
MATCH static u32 Battle_RollBaseDamage(u8 attacker_slot, u8 target_slot, u8 skip_reduction) {
    s32 damage;
    s32 band;

    if (attacker_slot < PARTY_SLOT_COUNT) {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - g_BattleCalcStats[0].defense;
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        damage += RANDOM_MASK(1);
    } else if (target_slot < PARTY_SLOT_COUNT) {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - (Battle_CalcPartyDefense() & HALF_MASK);
        else
            damage = base;
        HOOK_ENEMY_CHIP_BAND(damage, band);
        damage <<= 8;
        damage += (ENEMY_COMBATANT(attacker_slot).level << 8) * (((RANDOM_MOD(2)) + 2) << 8) /
                  (s_BattleDamageBandDivisors[band & BYTE_MASK] << 8);
        damage >>= 8;
        damage += RANDOM_MASK(1);
    } else {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - g_BattleCalcStats[0].defense;
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        damage += RANDOM_MASK(1);
    }
    return (s16)(Battle_ScaleDamage(attacker_slot, target_slot, damage));
}

/* func_801DCCB0 */
MATCH static u32 Battle_CalcPartyDefense(void) {
    u32 total;
    u32 i;
    u32 sum;
    u16 half;

    total = 0;
    i     = 0;
    if (g_Battle.party_count != 0u) {
        do {
            total += g_Game.members[i & BYTE_MASK].chr.stats.defense;
            i = i + 1u;
        } while ((i & BYTE_MASK) < g_Battle.party_count);
    }
    half = total;
    Seam_OnZeroDivisor(g_Battle.party_count, return g_BattleCalcStats[0].defense >> 1u);
    sum = half / g_Battle.party_count;
    return (sum + g_BattleCalcStats[0].defense) >> 1u;
}

/* func_801DCD50 */
MATCH static u32 Battle_ScaleDamage(u32 unused, u8 battler_index, s32 damage_value) {
    s32  value;
    s32  damage;
    u32  slot;
    s16* scratch;
    u16  elements;
    s16  element;

    damage = damage_value << 8;
    value  = (0x100 - ((damage / 0x3E800) << 17)) >> 8;
    CLAMP_MIN(value, 0xCD);
    scratch  = g_ScratchPad.cells.halves;
    damage   = ((damage * value) >> 8) * g_BattleDamageMultipliers[RANDOM_MASK(7u)] >> 8;
    elements = *scratch;
    if (elements & (ELEM_FIRE | ELEM_FROST | ELEM_ELECTRIC | ELEM_EARTH | ELEM_WIND)) {
        element = Battle_SumElementDamage(battler_index, elements);
        damage  = (damage * element) / PERCENT_FULL;
    }
    if ((*scratch & ELEM_HOLY) != 0u) {
        if (BATTLER_IS_PLAYER(battler_index)) {
            damage = (damage *
                      g_BattleResistanceRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_HOLY]]) /
                     PERCENT_FULL;
        } else {
            slot   = battler_index - BATTLE_PARTY_CHARACTERS_COUNT;
            damage = (damage * g_BattleResistanceRates[g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_HOLY]]) /
                     PERCENT_FULL;
        }
    }

    if ((damage & BYTE_MASK) >= 0x80) {
        damage += 256;
    }
    return ((damage << 8) >> 16);
}

/* func_801DCEF8 */
MATCH void Battle_SetPoisonDamage(u32 battler_index) {
    s32 damage;

    battler_index &= BYTE_MASK;
    if (BATTLER_IS_PLAYER(battler_index)) {
        if (HAS_STATUS(g_Game.members[battler_index], STATUS_POISONED)) {
            damage                                         = (g_Game.members[battler_index].chr.hp + 5) / 10;
            g_Game.members[battler_index].u.turn.hp_change = damage;
        }
    } else {
        if ((ENEMY_COMBATANT(battler_index).status & STATUS_POISONED) != 0u) {
            damage                                        = (ENEMY_COMBATANT(battler_index).hp + 5) / 10;
            ENEMY_COMBATANT(battler_index).turn.hp_change = damage;
        }
    }
}

/* func_801DCFD0 */
MATCH static void Battle_CopyMembersToCharacters(void) {
    u8 index;

    /* Using g_Game.party_size hoists its address into v1 instead of v0 at +0x0. */
    for (index = 0; index < g_PartySize; index++) {
        g_SaveData.characters[g_Game.members[index].character_index] = g_Game.members[index].chr;
    }
}

/* func_801DD08C */
MATCH void Battle_CopyCharactersToMembers(void) {
    u8 index;

    for (index = 0; index < g_Battle.party_count; index++) {
        g_Game.members[index].chr = g_SaveData.characters[g_Game.members[index].character_index];
    }
}

/* Merged from battle_turn_queue.c */
/* The turn queue: cancelling and inserting a turn. */

/* Rotate one signed work pair according to the mode byte. */
static inline void Battle_RotateWorkPair(PartyMember* work, s32 index_a, s32 index_b) {
    enum {
        ROTATE_NONE,
        ROTATE_90,
        ROTATE_180,
        ROTATE_270
    };

    s32 a;
    s32 b;
    s32 facing = work->facing;

    switch (facing) {
        case ROTATE_NONE:
            return;
        case ROTATE_90:
            a = -work->vars[index_b];
            b = work->vars[index_a];
            break;
        case ROTATE_180:
            a = -work->vars[index_a];
            b = -work->vars[index_b];
            break;
        case ROTATE_270:
            /* Inlining the swap here adds a jump and changes the branch at +0x14. */
            goto rotate_270;
        default:
            return;
    }
    work->vars[index_a] = a;
    work->vars[index_b] = b;
    return;
rotate_270:
    b                   = work->vars[index_a];
    work->vars[index_a] = work->vars[index_b];
    work->vars[index_b] = -b;
}

/* clears the small local/enemy action scratch flags for one battler
 * and removes it from the ranked owner list if present.
 */
/* func_801DD14C */
MATCH void Battle_CancelTurn(u8 battler_index) {
    u8 index;

    if (BATTLER_IS_PLAYER(battler_index)) {
        g_Game.members[battler_index].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_DEFENDING;
        g_Game.members[battler_index].u.turn.command.type = BATTLE_COMMAND_EXAMINE;
        g_Game.members[battler_index].u.turn.action_flags.value &= ~BATTLER_ACTION_ABILITY_ALT_POSE;
    } else {
        u32 damage_flags                                       = ENEMY_COMBATANT(battler_index).turn.damage_flags.value;
        ENEMY_COMBATANT(battler_index).turn.command.type       = BATTLE_COMMAND_EXAMINE;
        ENEMY_COMBATANT(battler_index).turn.damage_flags.value = damage_flags & ~BATTLER_DAMAGE_DEFENDING;
    }

    index = 0u;
    while (index < g_Battle.turn_count) {
        if (battler_index == g_Battle.turn_order[index]) {
            g_Battle.turn_order[index] = GAME_NONE;
        }
        index += 1u;
    }
}

/* func_801DD26C */
MATCH void Battle_InsertTurnFirst(s8 battler) {
    Seam_ReturnIfOutOfBounds(g_Battle.turn_cursor - 1u, BATTLE_TURN_SLOT_COUNT);
    g_Battle.turn_order[--g_Battle.turn_cursor] = battler;
}

/* func_801DD29C */
MATCH void Battle_QueueAttackCommands(void) {
    /* Direct member_index adds a second base and moves the branch target at +0x14. */
    s8* cursor = (s8*)&g_Battle + DECOMP_OFFSETOF(BattleState, command_count);

    if (*cursor < BATTLE_PARTY_CHARACTERS_COUNT) {
        s8* count = cursor;

        while (*count < BATTLE_PARTY_CHARACTERS_COUNT) {
            u8 member = g_Battle.command_order[*count];
            if (member == GAME_NONE) {
                break;
            }
            SIBLING_REF(count, BattleState, command_count, member_index, s8) = member;
            g_Game.members[member].u.turn.command.type                       = BATTLE_COMMAND_ATTACK;
            member = SIBLING_REF(count, BattleState, command_count, member_index, s8);
            g_Game.members[member].u.turn.command.target = BATTLE_PARTY_CHARACTERS_COUNT;
            (*count)++;
        }
    }
}

/* func_801DD350 */
MATCH void Effect_RotatePosition(PartyMember* work) {
    Battle_RotateWorkPair(work, 0, 1);
}

/* func_801DD3CC */
MATCH void Battle_RotateEscapeVelocity(PartyMember* work) {
    Battle_RotateWorkPair(work, 3, 4);
}

/* func_801DD448 */
MATCH u8 Battle_CanPartyReprisal(void) {
    PartyMember* work;
    u8           threshold;

    HOOK_FUNC(HOOK_FUNC_BATTLE_CAN_PARTY_REPRISAL, u8);
    if (g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) {
        g_Battle.flags &= ~BATTLE_STATE_REPRISAL_PENDING;
        return 0u;
    }

    work = g_Game.current;
    if ((work->u.turn.damage_flags.value & BATTLER_DAMAGE_EXAMINING) != 0u) {
        return 0u;
    }
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        return 0u;
    }
    if (HAS_STATUS(*work, STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING | STATUS_EGG | STATUS_KO)) {
        return 0u;
    }
    if ((g_Battle.action_type == BATTLE_ACTION_ABILITY) && (g_Battle.action_id == ABILITY_TIMED_BLOW)) {
        return 0u;
    }

    if ((g_Battle.action_lock != 0u) &&
        ((g_Game.current->u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
        return 0u;
    }

    work = g_Game.current;
    if ((work->u.turn.damage_flags.value & BATTLER_DAMAGE_REPRISAL) == 0u) {
        threshold = HOOK_VALUE(HOOK_CRIT_CHANCE, work->chr.stats.reprisal_chance, work->slot, 1);
        return (RANDOM_PERCENT()) < threshold;
    }
    return 1u;
}

/* Merged from battle_party_stats.c */
/* The party member records of a battle: experience, slots, stats kept for the end. */

static u8 Battle_IsExpRecipient(u8 battler_index);

/* func_801DD59C */
MATCH s32 Battle_GivePartyExp(s32 exp_gain) {
    u32 i;
    u32 index;

    HOOK_FUNC(HOOK_FUNC_BATTLE_GIVE_PARTY_EXP, s32, exp_gain);
    i = 0;
    if (g_Battle.party_count != 0u) {
        do {
            index = i & BYTE_MASK;
            if (HOOK_VALUE(HOOK_EXP_RECIPIENT, (bool)Battle_IsExpRecipient(index), index)) {
                u32 limit = HOOK_VALUE(HOOK_LIMIT_EXP, HOOK_CAP(exp, 9999999U));
                u8  slot  = Battle_GetCharacterSlot(g_Game.members[index].chr.character_id);

                g_SaveData.characters[slot].exp = Seam_AddSatU32(g_SaveData.characters[slot].exp, exp_gain, limit);
            }
            i += 1u;
        } while ((i & BYTE_MASK) < g_Battle.party_count);
    }
    return exp_gain;
}

/* refreshes one local record's activation and reports whether its
 * `0x400` flag is clear.
 */
/* func_801DD704 */
MATCH static u8 Battle_IsExpRecipient(u8 battler_index) {
    u32 flags;

    if (Battle_SlotIsBlocked(battler_index) == 0u) {
        flags = g_Game.members[battler_index].u.turn.action_flags.value & BATTLER_ACTION_SELECT_EXCLUDED;
        return flags == 0u;
    }
    return 0u;
}

/* func_801DD760 */
MATCH static void* Battle_GetBattlerRecord(u8 battler_index) {
    if (BATTLER_IS_PLAYER(battler_index)) {
        return &g_Game.members[battler_index];
    }

    return &ENEMY_COMBATANT(battler_index);
}

/* func_801DD7AC */
MATCH u8 Battle_GetCharacterSlot(s32 selector) {
    u8 slot = g_CharSlot[selector & BYTE_MASK];

    if ((slot & BYTE_MASK) == 7) {
        slot = 0;
    }
    return slot;
}

/* func_801DD7D8 */
MATCH s32 Battle_WrapTargetIndex(s32 max_index, s32 min_index, s32 index) {
    s32 low_below_current;

    low_below_current = max_index < index;
    if (min_index > index) {
        return max_index;
    }
    if (low_below_current) {
        return min_index;
    }
    return index;
}

/* func_801DD800 */
MATCH void Battle_UpdateBlink(void) {
    u8* blink;

    u8 level;
    /* FAKE: without the copy, the blink address loads into a1 instead of a2 at +0x00. */
    FAKE_REG(u8, keep, "a1");
    /* FAKE: unpinned next reverses bne to beq at +0x44. */
    FAKE_REG(u8, next, "v0");

    blink = &g_Battle.blink;
    level = *blink;
    if (level > 30) {
        g_Battle.blink_down = 1;
    }
    keep = level;
    if (level == 0) {
        g_Battle.blink_down = 0;
    }
    if (g_Battle.blink_down == 1) {
        next = keep - 2;
    } else {
        next = level + 2;
    }
    *blink = next;
}

/* func_801DD858 */
MATCH void Battle_PlayEffectSE(u32 effect_index) {
    u16* base;
    u16* sounds;

    effect_index &= BYTE_MASK;
    base   = g_BattleEffectSEIds;
    sounds = base + effect_index * 3;

    SND_SEPlay(sounds[g_Game.current->script_section.value]);
}

/* func_801DD8AC */
MATCH void Battle_SaveMemberStats(u32 battler_index) {
    s32 character_index;
    u16 flags;

    battler_index &= BYTE_MASK;
    if (ACTOR_IN_USE(g_Game.members[battler_index])) {
        character_index                                  = g_Game.members[battler_index].character_index;
        g_SaveData.characters[character_index].hp        = g_Game.members[battler_index].chr.hp;
        g_SaveData.characters[character_index].ap        = g_Game.members[battler_index].chr.ap;
        g_SaveData.characters[character_index].willpower = g_Game.members[battler_index].chr.willpower;
        flags =
            g_Game.members[battler_index].chr.status & (STATUS_KO | STATUS_LOW_HP | STATUS_POISONED | STATUS_CONFUSED);
        g_Game.members[battler_index].chr.status      = flags;
        g_SaveData.characters[character_index].status = flags;
    }
}

/* func_801DD978 */
MATCH void Battle_PickTopLevelEnemy(void) {
    u8  max;
    u8  slot;
    u8  result;
    u16 min;
    u16 value;
    u16 base;
    u16 first;

    max = 0u;
    for (slot = BATTLE_PARTY_CHARACTERS_COUNT; slot < COMBATANT_COUNT; slot += 1u) {
        if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0u) {
            value = ENEMY_COMBATANT((slot & BYTE_MASK)).level;
            if (max < value) {
                max = value;
            }
        }
    }

    min    = 0xFFFFu;
    result = 0u;
    for (slot = BATTLE_PARTY_CHARACTERS_COUNT; slot < COMBATANT_COUNT; slot += 1u) {
        if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0u) {
            first = ENEMY_COMBATANT((slot & BYTE_MASK)).level;
            if (max == first) {
                base = ENEMY_COMBATANT((slot & BYTE_MASK)).hp;
                if (base <= min) {
                    min    = base;
                    result = slot;
                }
            }
        }
    }

    g_Battle.target_selector = result;
}

/* Merged from battle_status_fade.c */
/* The status fade effects. */

/* func_801DDAB4 */
MATCH void Battle_StartStatusFade(u32 status) {
    if ((status & STATUS_POISONED) != 0u) {
        GFX_PaletteAllocFade(SELF(void), -6, -10, 0, 0);
    }
}

/* func_801DDAF0 */
MATCH static void Battle_SpawnPartyEffect(void) {
    PartyMember* target;
    PartyMember* source;
    u32          index;

    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 6u) & BYTE_MASK;
    target                              = SELF(PartyMember);
    g_BattleEffects[index].arg.count    = 0u;
    source                              = SELF(PartyMember);
    g_BattleEffects[index].target.party = target;
    g_BattleEffects[index].pos.x        = source->pos.x;
    g_BattleEffects[index].pos.y        = source->pos.y;
    g_BattleEffects[index].pos.z.fixed  = source->pos.z.fixed;
}

/* func_801DDB7C */
MATCH void Battle_SpawnActorEffects(void) {
    PartyMember*  work;
    EnemyBattler* enemy;
    u8            index;

    index = 0u;
    while (index < BATTLE_PARTY_CHARACTERS_COUNT) {
        if (ACTOR_IN_USE(g_Game.members[index])) {
            work = &g_Game.members[index];
            SELF_SET(work);
            g_GameState = work;
            Battle_SpawnPartyEffect();
        } else {
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0u);
        }
        index += 1u;
    }

    index = BATTLE_PARTY_CHARACTERS_COUNT;
    while (index < COMBATANT_COUNT) {
        if (ACTOR_IN_USE(ENEMY_COMBATANT(index))) {
            enemy = &ENEMY_COMBATANT(index);
            SELF_SET(enemy);
            g_BattleCurrentEnemy = enemy;
            Battle_SpawnPartyEffect();
        } else {
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0u);
        }
        index += 1u;
    }
}

/* func_801DDCB4 */
MATCH u8 Battle_RollStatusRecovery(u32 battler_index) {
    u32       counter_slot;
    u32       resistance_slot;
    u8        counter;
    const u8* penalty;
    s32       limit;
    s32       r100;
    const u8* penalties;

    counter_slot = battler_index & BYTE_MASK;
    if (BATTLER_IS_PLAYER(counter_slot)) {
        counter = g_Game.members[counter_slot].u.turn.counter;
    } else {
        counter = ENEMY_COMBATANT(counter_slot).turn.counter;
    }
    if (counter == 0u) {
        return 0u;
    }

    r100 = RANDOM_PERCENT();
    if (counter < 3u ? (s_BattleStatusRecoveryChances[counter] >= r100) : (r100 < 76)) {
        return HOOK_VALUE(HOOK_STATUS_RECOVERY, 1u, counter_slot);
    }

    /* Reusing counter_slot across the roll changes mfhi from a2 to a1 at +0x8C. */
    penalties       = s_BattleStatusRecoveryPenalties;
    resistance_slot = battler_index & BYTE_MASK;
    if (BATTLER_IS_PLAYER(resistance_slot)) {
        penalty = &penalties[g_Game.members[resistance_slot].chr.stats.resistances[RES_INDEX_STATUS]];
    } else {
        penalty = &penalties[ENEMY_COMBATANT(resistance_slot).stats.resistances[RES_INDEX_STATUS]];
    }

    limit = 10000 - *penalty * 50;
    return HOOK_VALUE(HOOK_STATUS_RECOVERY, (RANDOM_MOD(10000) <= limit) ? 1u : 0u, counter_slot);
}

/* Merged from battle_end.c */
/* The end of a battle: victory, defeat and the return to the area. */

/* func_801DDE7C */
MATCH u8 Battle_RestoreItem(u32 counter_index, u32 packed_value) {
    u32   table_index;
    char* counter_table;
    char* value_table;
    char* counter_ptr;
    char  counter;

    table_index   = (packed_value >> 8) & BYTE_MASK;
    counter_table = (char*)g_ItemCategoryCounts[table_index];
    counter_ptr   = counter_table + (counter_index & BYTE_MASK);
    counter       = *counter_ptr;
    /* Unequipping gear can reuse a row vacated by a queued item. */
    if (HOOK_FIX(HOOK_FIX_ITEM_ROLLBACK) && counter != 0 &&
        g_ItemCategoryIds[table_index][counter_index & BYTE_MASK] != (packed_value & BYTE_MASK)) {
        return DECOMP_RESTORE_DISPLACED_ITEM(table_index, packed_value & BYTE_MASK);
    }
    if (counter == 'c') {
        return 1u;
    }
    *counter_ptr                           = counter + 1;
    value_table                            = (char*)g_ItemCategoryIds[table_index];
    value_table[counter_index & BYTE_MASK] = packed_value;
    return 0u;
}

/* func_801DDED8 */
MATCH void Battle_EndVictory(void) {
    (void)HOOK_EVENT(HOOK_BATTLE_END, 1);
    Battle_SetEnding(1);
}

/* func_801DDF00 */
MATCH void Battle_EndDefeat(void) {
    (void)HOOK_EVENT(HOOK_BATTLE_END, 2);
    Battle_SetEnding(2);
}

/* func_801DDF28 */
MATCH void Battle_EndToArea(void) {
    (void)HOOK_EVENT(HOOK_BATTLE_END, 3);
    Battle_SetEnding(3);
}

/* func_801DDF50 */
MATCH u8 Battle_PlayVoiceLine(u16 entry_id, u32 table_index) {
    u32* table;
    u32* entry;
    u32  id;

    table = (u32*)g_BattleVoiceLists[table_index & BYTE_MASK];
    if (table == (u32*)0) {
        /* no table for this type */
        goto no_match;
    }
    entry = table;
    if (*entry == 0xFFFFFFFFu) {
        /* empty table */
        goto no_match;
    }
    id = entry_id & BYTE_MASK;
    while ((*entry != 0xFFFFFFFFu) && (*(u16*)((u8*)entry + 2) != id)) {
        entry += 1;
    }
    if (*entry != 0xFFFFFFFFu) {
        /* matched entry: submit its effect id */
        goto call_effect;
    }

no_match:
    return 1u;

call_effect:
    SND_XAStartStream((*entry & HALF_MASK) + 0x1000u, 1u);
    return 0u;
}

/* Merged from battle_slot_state.c */
/* The turn cursor, the stat and rate scaling and the pending state of the battle slots. */

/* func_801DDFEC */
MATCH void Battle_RestoreQueuedItem(u32 battler_index) {
    u32 index;
    u32 battler;
    u32 substate;

    if ((battler_index & BYTE_MASK) >= 3u) {
        return;
    }
    index = g_Battle.turn_cursor - 1u;
    /* enter the scan at its bound test */
    goto check;
    for (;;) {
    body:
        battler = g_Battle.turn_order[index & BYTE_MASK];
        if (battler == (battler_index & BYTE_MASK)) {
            Seam_ReturnIfOutOfBounds(battler, BATTLE_PARTY_CHARACTERS_COUNT);
            if (g_Game.members[battler].u.turn.command.type != BATTLE_COMMAND_ITEM) {
                return;
            }
            substate = g_Game.members[battler].u.turn.command.id;
            if ((substate >> 8) != 0u) {
                return;
            }
            Battle_RestoreItem(g_Game.members[battler].u.turn.choice, substate);
            return;
        }
        index += 1u;
    check:
        if ((index & BYTE_MASK) < g_Battle.turn_count) {
            /* next ranked owner */
            goto body;
        }
        return;
    }
}

/* func_801DE0AC */
MATCH s16 Battle_ScaleStat(s32 stat, s32 percent) {
    s32 scaled;

    scaled = (stat * percent) / PERCENT_FULL;
    HOOK_SCALE_STAT_CLAMP(scaled);
    if (scaled >= HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 999)) + 1) {
        scaled = HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 999));
    }
    CLAMP_MIN(scaled, 0);
    return scaled;
}

/* func_801DE0F8 */
MATCH s16 Battle_ScaleByPercent(s32 base, s32 percent) {
    s32 scaled;

    scaled = (base * percent) / PERCENT_FULL;
    if (scaled >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)) + 1) {
        scaled = HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999));
    }
    CLAMP_MIN(scaled, 0);
    return scaled;
}

/* func_801DE144 */
MATCH s16 Battle_ScaleRate(s32 base, s32 percent) {
    s32 scaled;

    scaled = (base * percent) / PERCENT_FULL;
    if (scaled >= 101) {
        scaled = 100;
    }
    CLAMP_MIN(scaled, 0);
    return scaled;
}

/* func_801DE190 */
MATCH void Battle_SetSlotPending(u32 slot) {
    u16* pending_bits = &g_Battle.pending_slot_flags;

    *pending_bits |= BIT(Seam_SafeShiftCount(slot));
}

/* func_801DE1B0 */
MATCH void Battle_ClearSlotPending(u32 slot) {
    u16* pending_bits = &g_Battle.pending_slot_flags;

    *pending_bits &= ~(1u << Seam_SafeShiftCount(slot));
}

/* Arms a queued action for every live battler: copies the battler's work
 * record into the next free queued slot and seeds the slot's handler-index bytes.
 */
/* func_801DE1D4 */
MATCH void Battle_StartBattlerGhosts(void) {
    u8  index;
    u32 slot;
    s32 enemy;

    for (index = 0; index < COMBATANT_COUNT; index++) {
        if (index < 3) {
            if (!ACTOR_IN_USE(g_Game.members[index])) {
                continue;
            }
            if (g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_OWN_MODE) {
                continue;
            }
            slot                                       = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 7);
            *(Battler*)&g_BattleEffects[(u8)slot]      = *(Battler*)&g_Game.members[index];
            (&g_BattleEffects[(u8)slot])->target.party = &g_Game.members[index];
            SELF_SET(&g_Game.members[index]);
        } else {
            if (Battle_SlotIsBlocked(index)) {
                continue;
            }
            enemy = index - 3;
            if (g_BattleEnemyBattlers[enemy].turn.action_flags.value & BATTLER_ACTION_OWN_MODE) {
                continue;
            }
            slot                                       = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 7);
            *(Battler*)&g_BattleEffects[(u8)slot]      = *(Battler*)&g_BattleEnemyBattlers[enemy];
            (&g_BattleEffects[(u8)slot])->target.enemy = &ENEMY_COMBATANT(index);
            SELF_SET(&ENEMY_COMBATANT(index));
        }
        (&g_BattleEffects[(u8)slot])->effect_type    = 7;
        (&g_BattleEffects[(u8)slot])->slot_mode      = 0;
        (&g_BattleEffects[(u8)slot])->header.mode    = 0;
        (&g_BattleEffects[(u8)slot])->header.step    = 0;
        (&g_BattleEffects[(u8)slot])->action_step    = 3;
        (&g_BattleEffects[(u8)slot])->tint.rgb.flags = 0;
        (&g_BattleEffects[(u8)slot])->tint.rgb.r     = 0;
        (&g_BattleEffects[(u8)slot])->tint.rgb.b     = 0;
        (&g_BattleEffects[(u8)slot])->tint.rgb.g     = 0;
    }
}

/* Merged from battle_events.c */
/* The event slots and the messages queued by scripts. */

static u8 Battle_IsEventIdle(u8 event_type);

/* func_801DE43C */
MATCH void Battle_UpdateEvents(void) {
    StepHandlers5    handlers;
    u8               group;
    s8               event_slot;
    BattleEventSlot* slot;

    handlers                     = g_BattleEvents;
    g_Battle.outcome.event_flags = 0u;
    for (group = 0u; group < 2u; group++) {
        for (event_slot = 0; event_slot < (s32)ARRAY_COUNT(g_BattleEventSlots); event_slot++) {
            slot                 = &g_BattleEventSlots[event_slot];
            g_BattleCurrentEvent = slot;
            if ((slot->active != 0u) && (slot->group == group) &&
                ((slot->event_type & g_Battle.outcome.event_flags) == 0u)) {
                g_ScratchPad.cells.bytes[0] = event_slot;
                handlers.steps[slot->event_type]();
            }
        }
    }
}

/* func_801DE560 */
MATCH void Battle_QueueEvent(u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload) {
    u8 index;
    u8 active;

    index = 2u;
    while (index < ARRAY_COUNT(g_BattleEventSlots)) {
        active = g_BattleEventSlots[index].active;
        if (active == 0u) {
            g_BattleEventSlots[index].active     = active | 0x1u;
            g_BattleEventSlots[index].event_type = event_type;
            g_BattleEventSlots[index].value      = event_value;
            g_BattleEventSlots[index].group      = group;
            g_BattleEventSlots[index].timer      = timer;
            g_BattleEventSlots[index].payload    = payload;
            g_BattleEventSlots[index].text_style = 0u;
            return;
        }
        index += 1u;
    }
}

/* func_801DE60C */
MATCH void Battle_SetSlotEvent(u32 slot, u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload) {
    u8 active;

    slot &= BYTE_MASK;
    active                              = g_BattleEventSlots[slot].active;
    g_BattleEventSlots[slot].event_type = event_type;
    g_BattleEventSlots[slot].value      = event_value;
    g_BattleEventSlots[slot].group      = group;
    g_BattleEventSlots[slot].text_style = 0;
    g_BattleEventSlots[slot].active     = active | 1;
    g_BattleEventSlots[slot].timer      = timer;
    g_BattleEventSlots[slot].payload    = payload;
}

/* func_801DE690 */
MATCH void Battle_EventNoOp(void) {
}

/* func_801DE698 */
MATCH void Battle_RunMessageEvent(void) {
    BattleEventSlot* work;
    u8*              mask;
    u16              count;

    work = g_BattleCurrentEvent;
    if (work->timer != GAME_NONE) {
        mask = &g_Battle.outcome.event_flags;
        *mask |= work->event_type;
        count       = work->timer - 1;
        work->timer = count;
        if (count == 0) {
            work->active = 0;
            *mask &= ~g_BattleCurrentEvent->event_type;
            if ((Battle_IsEventIdle(1) & BYTE_MASK) != 0) {
                g_BattleMessageState = 0;
            }
            return;
        }
    }
    g_UIPanelTasks[4].v.vars[2] = g_ScratchPad.cells.bytes[0];
}

/* func_801DE754 */
MATCH void Battle_RunBannerEvent(void) {
    BattleEventSlot* event;
    BattleEventSlot* current;

    event = g_BattleCurrentEvent;
    g_Battle.outcome.event_flags |= event->event_type;
    if (event->timer != GAME_NONE) {
        event->timer--;
    }
    /* Reusing event changes the timer reload base from v1 to a1 at +0x44. */
    current = g_BattleCurrentEvent;
    if (current->timer == 0u) {
        current->active = 0;
        if (Battle_IsEventIdle(4) != 0u) {
            g_UIPanelTasks[0].state = 2;
        }
    } else {
        g_UIPanelTasks[0].v.vars[2] = g_ScratchPad.cells.bytes[0];
    }
}

/* func_801DE7FC */
MATCH void Battle_EventEndNoOp(void) {
}

/* func_801DE804 */
MATCH void Battle_ClearEventSlots(void) {
    u8 index;

    for (index = 0; index < ARRAY_COUNT(g_BattleEventSlots); index++) {
        g_BattleEventSlots[index].active     = 0;
        g_BattleEventSlots[index].event_type = 0;
        g_BattleEventSlots[index].value      = 0;
    }
}

/* func_801DE858 */
MATCH static u8 Battle_IsEventIdle(u8 event_type) {
    u8 index;

    for (index = 0; index < ARRAY_COUNT(g_BattleEventSlots); index++) {
        if (g_BattleEventSlots[index].active && g_BattleEventSlots[index].event_type == event_type) {
            return false;
        }
    }
    return true;
}

/* func_801DE8C0 */
MATCH void Battle_AddMessage(u8 index, u8 record_type, u8* text) {
    u8 cursor;

    g_BattleMessages[g_BattleMessageWriteIndex].flags       = index;
    g_BattleMessages[g_BattleMessageWriteIndex].record_type = record_type;
    cursor                                                  = g_BattleMessageWriteIndex;
    g_BattleMessages[cursor].text                           = text;
    g_BattleMessageWriteIndex                               = (cursor + 1u) & (ARRAY_COUNT(g_BattleMessages) - 1);
}

/* func_801DE92C */
MATCH u8 Battle_HasPendingMessages(void) {
    BATTLE_HAS_PENDING_MESSAGES_BODY();
}

/* func_801DE94C */
MATCH void Battle_SetTextActionName(u32 action_index, s8 queue_type) {
    SYS_CopyString(g_TextVariables[15], s_BattleActionNames[action_index & BYTE_MASK], 12u);
    g_BattleEventSlots[0].value = queue_type;
}

/* func_801DE9A8 */
MATCH void Battle_SetTextPartyName(u32 party_slot) {
    SYS_CopyString(g_TextVariables[0],
                   g_SaveData.characters[g_CharSlot[g_Game.members[party_slot & BYTE_MASK].chr.character_id]].name,
                   CHARACTER_NAME_LENGTH);
}

/* func_801DEA18 */
MATCH void Battle_SetTextEnemyName(u32 enemy_index) {
    SYS_CopyString(g_TextVariables[0], ENEMY_COMBATANT(enemy_index & BYTE_MASK).name, 8u);
}

/* func_801DEA64 */
MATCH void Battle_ShowMessage(PartyMember* member) {
    u8* table;

    table = g_TextVariables[15];
    SYS_CopyString(table, member->chr.name, CHARACTER_NAME_LENGTH);
    if (g_Battle.preemptive_turn_active != 0u) {
        strcat((char*)table, (char*)s_BattleActionNames[1]);
    }
    Battle_SetSlotEvent(0u, 1u, 1u, 0u, GAME_NONE, table);
}

static inline void Battle_QueueVictorySE(u8 sound) {
    Battle_SetSlotEvent(0, 2, 0, 0, GAME_NONE, UI_MessageGetText(sound));
}

#define BATTLE_VICTORY_ROUND_COUNT  3
#define BATTLE_VICTORY_CHOICE_COUNT 2

/* func_801DEAE0 */
MATCH void Battle_PlayVictorySE(void) {
    struct {
        u8 ids[BATTLE_VICTORY_CHOICE_COUNT];
    } sounds[BATTLE_VICTORY_ROUND_COUNT];

    memcpy(sounds, s_BattleSEIds, sizeof(sounds));
    switch (g_Battle.round) {
        case 1:
            Battle_QueueVictorySE(sounds[0].ids[RANDOM_MASK(1)]);
            break;
        /* Combining round zero with default changes beq to bne at +0x40. */
        case 0:
            Battle_QueueVictorySE(sounds[2].ids[RANDOM_MASK(1)]);
            break;
        case 2:
        case 3:
        case 4:
            Battle_QueueVictorySE(sounds[1].ids[RANDOM_MASK(1)]);
            break;
        default:
            Battle_QueueVictorySE(sounds[2].ids[RANDOM_MASK(1)]);
            break;
    }
}

/* func_801DEBC4 */
MATCH void Battle_QueueScriptMessage(u32 script_index, u32 event_index) {
    u16 event_id;

    event_id = g_BattleEventMessageIds[script_index & BYTE_MASK][event_index & BYTE_MASK];
    Battle_QueueEvent(2u, 0u, 0u, 45u, UI_MessageGetText(event_id));
}

/* func_801DEC28 */
MATCH static void Battle_CopyTextPadded(u8* out, u8* text, s32 width, u32 max_chars) {
    u8  used   = 0;
    u8  length = max_chars & BYTE_MASK;
    u8* start  = text;
    u8  pad;

    while (used < length && *text++) {
        used++;
    }
    pad = (((width & BYTE_MASK) - used) / 2) + (used & 1);
    while (pad) {
        *++out = 0xFF;
        pad--;
    }

    text = start;
    for (used = 0; used < (max_chars & BYTE_MASK) && *text; used++) {
        *out++ = *text++;
    }
    *out = 0;
}
