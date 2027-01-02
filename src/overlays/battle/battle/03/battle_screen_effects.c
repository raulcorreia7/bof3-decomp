#include "battle_03.h"
#include "hooks/mods.h"
#include "platform/bounds.h"
#include "platform/port.h"

/* The screen flash, the pose actor and the screen fade. */

static void Battle_PlayPoseActor(void);
static void Battle_StartPoseActor(void);

/* func_801E63C0 */
MATCH void Battle_UpdateScreenFlash(void) {
    StepHandlers3 handlers;

    handlers = g_BattleScreenFlashStepHandlers;
    handlers.steps[g_BattleActiveEffect->header.mode]();
}

/* func_801E6420 */
MATCH void Battle_StartScreenFlash(void) {
    BattleEffect* slot;

    Battle_QueueEvent(1, 0, 0, 30,
                      BATTLER_IS_PLAYER(g_Battle.active_battler) ? s_BattleActionNames[7] : s_BattleActionNames[8]);
    slot                 = g_BattleActiveEffect;
    g_BattleMessageState = 1;
    slot->arg.count      = 2;
    slot->vars[0]        = 0x100;
    slot->vars[1]        = 0;
    g_BattleActiveEffect->header.mode++;
}

/* func_801E64B4 */
MATCH void Battle_RaiseScreenFlash(void) {
    BattleEffect* slot;
    s32           shade;

    g_AreaCameraOffsetZ -= g_BattleActiveEffect->vars[0];
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        shade = g_BattleActiveEffect->vars[1];
        Battle_DrawTile(0, 0, 11, ((Shl32(shade, 10)) + (Shl32(shade, 5)) + shade) & HALF_MASK, 1);
    } else {
        Battle_DrawTile(0, 0, 11, (Shl32(g_BattleActiveEffect->vars[1], 10)) & 0xFC00, 1);
    }
    slot                     = g_BattleActiveEffect;
    g_AreaCameraRefreshCount = 2;
    slot->vars[1] += 8;
    if (slot->arg.count != 0) {
        slot->arg.count -= 1;
        return;
    }
    slot->header.mode += 1;
    g_BattleActiveEffect->arg.count = 2;
}

/* func_801E65F8 */
MATCH void Battle_LowerScreenFlash(void) {
    BattleEffect* slot;
    s32           shade;
    u8            count;

    g_AreaCameraOffsetZ += g_BattleActiveEffect->vars[0];
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        /* Replicates the slot's +0x10 cell into all three 5-bit color channels. */
        shade = g_BattleActiveEffect->vars[1];
        Battle_DrawTile(0, 0, 11, ((Shl32(shade, 0xA)) + (Shl32(shade, 5)) + shade) & HALF_MASK, 1);
    } else {
        /* Only the red channel of the scaled color is kept. */
        Battle_DrawTile(0, 0, 11, (Shl32(g_BattleActiveEffect->vars[1], 0xA)) & 0xFC00, 1);
    }
    slot                     = g_BattleActiveEffect;
    g_AreaCameraRefreshCount = 2;
    slot->vars[1] -= 8;
    count = slot->arg.count;
    if (count != 0) {
        slot->arg.count = count - 1;
        return;
    }
    Effect_Reset();
}

#define BATTLE_POSE_ACTOR_MODE_COUNT 2

/* func_801E6724 */
MATCH void Battle_UpdatePoseActor(void) {
    Callback handlers[BATTLE_POSE_ACTOR_MODE_COUNT] = {Battle_StartPoseActor, Battle_PlayPoseActor};

    g_Scripts = BATTLE_SCRIPT_TABLE;
    handlers[SELF(PartyMember)->header.mode]();
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801E679C */
MATCH static void Battle_StartPoseActor(void) {
    PartyMember* work;
    u8*          table;

    SELF(PartyMember)->draw_layer   = 0;
    SELF(PartyMember)->sheet_page   = 0x1D;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->active_flags = 0x84;
    SELF(PartyMember)->clut_select  = g_BattlePoseActorCluts[SELF(PartyMember)->fade.vars] + 0xB0;
    SELF(PartyMember)->palette_8bit = 0;
    work                            = SELF(PartyMember);
    work->rotation                  = 0;
    work->script_section.value      = 0;
    if (SELF(PartyMember)->fade.vars != 6) {
        if ((u32)(SELF(PartyMember)->facing - 1) < 2) {
            SELF(PartyMember)->mirror = 1;
        } else {
            SELF(PartyMember)->mirror = 0;
        }
    } else if (SELF(PartyMember)->facing & 0x1) {
        SELF(PartyMember)->mirror = 1;
    } else {
        SELF(PartyMember)->mirror = 0;
    }
    SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    table                          = g_BattlePoseActorScripts + (SELF(PartyMember)->fade.vars << 1);
    Script_Select(table[SELF(PartyMember)->facing >> 1]);
    Area_AddActor();
}

/* func_801E68EC */
MATCH static void Battle_PlayPoseActor(void) {
    if (Script_AnimStepLoop() & BYTE_MASK) {
        Effect_Reset();
        return;
    }
    Area_AddActor();
}

/* func_801E6930 */
MATCH void Battle_UpdateScreenFade(void) {
    StepHandlers3 handlers;

    handlers = g_BattleScreenFadeStepHandlers;
    handlers.steps[g_BattleActiveEffect->header.mode]();
}

/* func_801E6990 */
MATCH void Battle_StartScreenFade(void) {
    PartyMember* work;

    SELF(PartyMember)->arg.count = 0;
    work                         = SELF(PartyMember);
    work->header.mode++;
}

/* func_801E69C0 */
MATCH void Battle_RaiseScreenFade(void) {
    u8 shade;
    u8 next;

    shade                       = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.bytes[2] = shade;
    g_ScratchPad.cells.bytes[1] = shade;
    g_ScratchPad.cells.bytes[0] = shade;
    Battle_DrawFadeTile(0, 0, 11);
    next                         = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = next;
    if (next == 0xFFu) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801E6A54 */
MATCH void Battle_HoldScreenFade(void) {
    PartyMember* work;
    u8           shade;

    ScratchPad* sp;

    work               = SELF(PartyMember);
    shade              = work->arg.count;
    sp                 = SPAD(0u);
    sp->cells.bytes[2] = shade;
    sp->cells.bytes[1] = shade;
    sp->cells.bytes[0] = shade;
    Battle_DrawFadeTile(0, 0, 11);
}

/* func_801E6AA0 */
MATCH void Battle_DispatchScreenEffectMode(void) {
    StepHandlers3 handlers;

    handlers = g_BattleScreenEffectModeStepHandlers;
    handlers.steps[SELF(PartyMember)->header.mode]();
    if (ACTOR_IN_USE(*SELF(PartyMember))) {
        Area_AddActor();
    }
}

/* func_801E6B28 */
MATCH void Battle_StartScreenEffect(void) {
    u32 type;

    Area_SceneSelectRecord(0x18);
    SELF(PartyMember)->active_flags = 0x80;
    SELF(PartyMember)->mirror       = 0;
    type                            = g_Battle.action->ability_id;
    if ((g_AbilityTraits[type].mask & 0x200u) != 0u) {
        Script_Select(0);
    } else {
        Script_Select(2);
    }
    SELF(PartyMember)->header.mode += 1;
}

/* func_801E6BC8 */
MATCH void Battle_ScreenFlashWaitAnim(void) {
    if (Script_AnimStepLoop() != 0u) {
        SELF(PartyMember)->header.mode++;
        SELF(PartyMember)->arg.count = 0x10;
    }
}

/* func_801E6C20 */
MATCH void Battle_ScreenFlashCountdown(void) {
    Script_AnimStepOnce();
    if (--SELF(PartyMember)->arg.count == 0) {
        g_Battle.flags |= BATTLE_STATE_LEARN_DONE;
        Effect_Reset();
    }
}

/* Merged from battle_ailments.c */
/* The ailment actors and the battler ghosts. */

static void Battle_CopyBattlerGhost(void);

/* func_801E6C84 */
MATCH void Battle_UpdateAilmentActor(void) {
    StepHandlers5 handlers;

    handlers = g_BattleAilmentActorStepHandlers;
    if (g_Battle.phase.mode != BATTLE_MODE_RESULT) {
        g_Scripts = BATTLE_SCRIPT_TABLE;
        handlers.steps[SELF(PartyMember)->header.mode]();
        g_Scripts = AREA_SCRIPT_TABLE;
    }
}

/* func_801E6D28 */
MATCH void Battle_WaitAilment(void) {
    u8  slot;
    u16 flags;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_LOADING) != 0 && g_BattleEffectBattler->slot == g_Battle.active_battler) {
        return;
    }
    slot = g_BattleEffectBattler->slot;
    if (BATTLER_IS_PLAYER(slot)) {
        if (Battle_SlotIsBlocked(slot) & BYTE_MASK) {
            return;
        }
        flags = g_Game.members[g_BattleEffectBattler->slot].chr.status;
    } else {
        if (Battle_SlotIsBlocked(slot) & BYTE_MASK) {
            return;
        }
        flags = ENEMY_COMBATANT(g_BattleEffectBattler->slot).status;
    }
    flags &= STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING;
    if (flags != 0) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801E6E54 */
MATCH void Battle_StartAilmentActor(void) {
    PartyMember* sprite;
    PartyMember* work;
    s32          index;
    u8           slot;

    SELF(PartyMember)->param.timer = 0;
    slot                           = Battle_NextAilment();
    index                          = slot & BYTE_MASK;
    if ((index != GAME_NONE) && (s_BattleBattlerStepIds[index] != 0xFF)) {
        SELF(PartyMember)->param.timer  = slot;
        SELF(PartyMember)->draw_layer   = 2;
        SELF(PartyMember)->sheet_page   = 5;
        SELF(PartyMember)->sheet_row    = 0xF0;
        SELF(PartyMember)->active_flags = 0x80;
        SELF(PartyMember)->clut_select  = 0xFF;
        SELF(PartyMember)->palette_8bit = 0;

        sprite                        = SELF(PartyMember);
        sprite->rotation              = 0;
        sprite->script_section.value  = 1;
        SELF(PartyMember)->scale_flag = 0;

        work          = SELF(PartyMember);
        work->scale.y = COORD_ONE;
        work->scale.x = COORD_ONE;
        work->vars[3] = 0x666;
        work->vars[0] = 0;
        work->timer   = 60;
        Battle_PlaceAilmentActor();
        Script_Select(s_BattleBattlerStepIds[index]);
        SELF(PartyMember)->header.mode += 2;
    }
}

/* func_801E6FA0 */
MATCH void Battle_RestartAilmentActor(void) {
    SELF(PartyMember)->header.mode = 0;
}

static inline u32 Battle_AilmentFlags(u8 slot) {
    if (BATTLER_IS_PLAYER(slot)) {
        return g_Game.members[slot].chr.status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
    }
    return ENEMY_COMBATANT(slot).status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
}

/* func_801E6FB0 */
MATCH void Battle_RunAilmentActor(void) {
    u8 id;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_LOADING) &&
        ((g_BattleEffectBattler->slot == g_Battle.active_battler) ||
         ((g_Battle.action_type == BATTLE_ACTION_ABILITY) &&
          ((g_Battle.action_id == ABILITY_ACCESSION) || (g_Battle.action_id == ABILITY_TEMPTATION))))) {
        SELF(PartyMember)->header.mode += 1;
        return;
    }
    if (SELF(PartyMember)->timer == 0) {
        id = Battle_NextAilment();
        if (id == GAME_NONE) {
            Effect_Reset();
            return;
        }
        SELF(PartyMember)->clut_select = 0xFF;
        SELF(PartyMember)->timer       = 60;
        if (SELF(PartyMember)->param.timer != id) {
            Script_Select(s_BattleBattlerStepIds[id]);
            SELF(PartyMember)->param.timer = id;
        }
    } else {
        SELF(PartyMember)->timer -= 1;
    }
    if (!Battle_AilmentFlags(g_BattleEffectBattler->slot)) {
        SELF(PartyMember)->header.mode = 0;
    }
    Battle_PlaceAilmentActor();
    Script_AnimStepLoop();
    Area_AddActor();
    if ((Battle_SlotIsBlocked(g_BattleEffectBattler->slot) & BYTE_MASK) && !ACTOR_IN_USE(*g_BattleEffectBattler)) {
        SELF(PartyMember)->header.mode = 0;
    }
}

/* func_801E71EC */
MATCH void Battle_WaitAilmentEffect(void) {
    if ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) != 0) {
        if (!Battle_AilmentFlags(g_BattleEffectBattler->slot)) {
            SELF(PartyMember)->header.mode = 0;
            return;
        }
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode - 1;
    }
}

#define BATTLE_GHOST_MODE_COUNT 2

/* func_801E72A8 */
MATCH void Battle_UpdateBattlerGhost(void) {
    Callback handlers[BATTLE_GHOST_MODE_COUNT];

    handlers[0] = Battle_CopyBattlerGhost;
    ReturnIfOob(SELF(PartyMember)->header.mode, 1);
    handlers[SELF(PartyMember)->header.mode]();
}

/* func_801E72F4 */
MATCH static void Battle_CopyBattlerGhost(void) {
    PartyMember* work;

    SELF(PartyMember)->header.flags = (g_BattleEffectBattler->header.flags | ACTOR_FLAG_SEMI_TRANSPARENT);
    SELF(PartyMember)->scale_flag   = g_BattleEffectBattler->scale_flag;

    work                = SELF(PartyMember);
    work->scale.x       = g_BattleEffectBattler->scale.x;
    work->scale.y       = g_BattleEffectBattler->scale.y;
    work->script_pc     = g_BattleEffectBattler->script_pc;
    work->frame_cells   = g_BattleEffectBattler->frame_cells;
    work->script_record = g_BattleEffectBattler->script_record;

    SELF(PartyMember)->anim_delay        = g_BattleEffectBattler->anim_delay;
    SELF(PartyMember)->script_step_count = g_BattleEffectBattler->script_step_count;

    work              = SELF(PartyMember);
    work->linked      = g_BattleEffectBattler->linked;
    work->script      = g_BattleEffectBattler->script;
    work->range_54    = g_BattleEffectBattler->range_54;
    work->clut_select = g_BattleEffectBattler->clut_select;

    SELF(PartyMember)->palette_8bit = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->mirror       = g_BattleEffectBattler->mirror;

    work = SELF(PartyMember);
    COORD3_COPY(work->pos, g_BattleEffectBattler->pos);

    Area_AddGridActor();
    if (!ACTOR_IN_USE(*g_BattleEffectBattler)) {
        Effect_Reset();
    }
    if (g_Battle.phase.mode != BATTLE_MODE_COMMANDS) {
        Effect_Reset();
    }
}

/* func_801E74B8 */
MATCH void Battle_DispatchAilmentMode(void) {
    StepHandlers5 handlers;

    handlers = g_BattleAilmentModeStepHandlers;
    handlers.steps[SELF(PartyMember)->header.mode]();
}

/* func_801E7528 */
MATCH void Battle_GhostStart(void) {
    g_BattleEffectBattler->scale_flag = 2;
    SELF(PartyMember)->header.mode++;
}

/* func_801E7558 */
MATCH void Battle_GhostWait(void) {
    Battle_DrainWorkCounter();
}

/* func_801E75B0 */
MATCH void Battle_GhostLoad(void) {
    u32 slot;

    if (g_BattleEffectBattler->script_section.value == 0) {
        slot = EMI_SLOT_REIU00;
        if (g_BattleEffectBattler->facing < 2u) {
            slot = EMI_SLOT_REID00;
        }
    } else {
        slot = EMI_SLOT_REIU01;
        if (g_BattleEffectBattler->facing < 2u) {
            slot = EMI_SLOT_REID01;
        }
    }
    EMI_ArchiveLoad(slot);
    SELF(PartyMember)->header.mode++;
}

/* installs the active battler's local work record as the scratchpad work record, refreshes the battle
 * tables and cursors for its slot, clears the record's low flag, then restores the previous record and advances its
 * counter.
 */
/* func_801E7634 */
MATCH void Battle_GhostApply(void) {
    PartyMember* saved;

    if (EMI_IsReady() != 0) {
        saved = SELF(PartyMember);
        SELF_SET(g_BattleEffectBattler);
        g_GameState = &g_Game.members[g_BattleEffectBattler->slot];
        Script_Select((g_BattleEffectBattler->facing + 4) & BYTE_MASK);
        GFX_PaletteFreeFadeTarget(&g_Game.members[SELF(PartyMember)->slot]);
        GFX_PaletteLoad((SELF(PartyMember)->slot << 6) + BATTLE_ACTION_BLOCK_TABLE, 0);
        Battle_StartStatusFade(g_Game.members[SELF(PartyMember)->slot].chr.status);
        GFX_PaletteUploadRows();
        g_Game.current->u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM_QUEUED;
        Battle_RebuildPartyStats();
        SELF_SET(saved);
        saved->header.mode++;
    }
}

/* clears one local work flag bit, then either integrates the local
 * velocity or resets the step and clears the selected record's pending flag.
 */
/* func_801E7778 */
MATCH void Battle_GhostGrow(void) {
    PartyMember* work;
    u8           flag;
    u32          index;
    u32          step;
    u32          value;

    g_BattleEffectBattler->header.flags &= ~ACTOR_FLAG_HIDDEN;
    work = g_BattleEffectBattler;
    step = work->scale.x;
    if (step != COORD_ONE) {
        work->scale.x = step + 0x2000;
    } else {
        work->scale_flag = 0;
        index            = g_BattleEffectBattler->slot;
        value            = g_Game.members[index].u.turn.damage_flags.value & ~BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
        g_Game.members[index].u.turn.damage_flags.value = value;
        Effect_Reset();
    }
}

/* Merged from battle_form_change.c */
/* The form change and form restore of a battler. */

static u8   Battle_IsDragonFormQueued(void);
static void Battle_EndFormRestore(void);
static void Battle_StartFormRestore(void);

/* func_801E7818 */
MATCH void Battle_UpdateFormChange(void) {
    StepHandlers5 table = g_BattleFormChangeStepHandlers;

    table.steps[SELF(PartyMember)->header.mode]();
}

/* sets the selected local record flag, advances its state, and moves
 * the shared battle work counter forward.
 */
/* func_801E7888 */
MATCH void Battle_StartFormChange(void) {
    PartyMember* work;
    u8           selection;

    selection = g_BattleEffectBattler->slot;
    (void)HOOK_EVENT(HOOK_FORM_CHANGE, selection);
    g_Game.members[selection].u.turn.damage_flags.value |= BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
    g_BattleEffectBattler->scale_flag = 2u;
    work                              = SELF(PartyMember);
    work->header.mode++;
}

/* func_801E78F0 */
MATCH void Battle_WaitFormChange(void) {
    Battle_DrainWorkCounter();
}

/* starts the EMI load of the party sprite archive of g_EmiLoadedCharacterIndex, front or back by the facing of
 * g_BattleEffectBattler, or one of the BRT variants while the party reloads, and advances the mode.
 */
/* func_801E7948 */
MATCH void Battle_StartCharacterLoad(void) {
    u32 slot;

    if (g_Battle.flags & BATTLE_STATE_RELOAD_PARTY) {
        if (Battle_IsDragonFormQueued() & BYTE_MASK) {
            if (g_SaveData.emi_loaded_character_index == 7) {
                slot = EMI_SLOT_BRTU247;
                if (g_BattleEffectBattler->facing < 2) {
                    slot = EMI_SLOT_BRTD247;
                }
                EMI_ArchiveLoad(slot);
            }
            if (g_SaveData.emi_loaded_character_index == 0xD) {
                slot = EMI_SLOT_BRTU457;
                if (g_BattleEffectBattler->facing < 2) {
                    slot = EMI_SLOT_BRTD457;
                }
                EMI_ArchiveLoad(slot);
            }
            if (g_SaveData.emi_loaded_character_index == 0xE) {
                slot = EMI_SLOT_BRTU467;
                if (g_BattleEffectBattler->facing < 2) {
                    slot = EMI_SLOT_BRTD467;
                }
                EMI_ArchiveLoad(slot);
            }
            if (g_SaveData.emi_loaded_character_index == 0xF) {
                slot = EMI_SLOT_BRTU478;
                if (g_BattleEffectBattler->facing < 2) {
                    slot = EMI_SLOT_BRTD478;
                }
                EMI_ArchiveLoad(slot);
            }
        } else if (g_BattleEffectBattler->facing < 2) {
            EMI_ArchiveLoad(g_SaveData.emi_loaded_character_index + EMI_SLOT_BPLD);
        } else {
            EMI_ArchiveLoad(g_SaveData.emi_loaded_character_index + EMI_SLOT_BPLU);
        }
    } else if (g_BattleEffectBattler->facing < 2) {
        HOOK_EMI_LOAD_DRAGON_ARCHIVE(25, 0, g_SaveData.emi_loaded_character_index,
                                     g_BattleDragonArchives[25][0][g_SaveData.emi_loaded_character_index]);
    } else {
        HOOK_EMI_LOAD_DRAGON_ARCHIVE(25, 1, g_SaveData.emi_loaded_character_index,
                                     g_BattleDragonArchives[25][1][g_SaveData.emi_loaded_character_index]);
    }
    SELF(PartyMember)->header.mode++;
}

/* func_801E7B34 */
MATCH static u8 Battle_IsDragonFormQueued(void) {
    u8 index;

    for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        if ((s_BattleBattlerTemplates[index].header.flags & PARTY_MEMBER_FLAG_OCCUPIED) == 0u) {
            return false;
        }
        if ((s_BattleBattlerTemplates[index].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) != 0u) {
            return true;
        }
    }
    return false;
}

#define BATTLE_BAR_SCALE_MAX 55

static inline u8 Battle_FormGaugeWidth(u16 amount, u16 maximum) {
    return ClampU8(DivSafe(amount * BATTLE_BAR_SCALE_MAX, maximum), amount && maximum, BATTLE_BAR_SCALE_MAX);
}

FIX_HELPER static inline void Battle_CancelGaugeAnimation(u8* delta, u16* steps, u8* direction) {
    *direction = 0;
    *delta     = 0;
    *steps     = 0;
}

FIX_HELPER static inline void Battle_CancelFormAnimations(MenuPanelTask* panel) {
    Battle_CancelGaugeAnimation(&panel->flags, &panel->u.battle.pad_08[0], &panel->v.gauge.w);
    Battle_CancelGaugeAnimation(&panel->ap_extra_bar, &panel->u.battle.pad_08[1], &panel->v.gauge.h);
}

static inline void Battle_RefreshFormPanel(void) {
    ReturnIfOob(SELF(PartyMember)->slot, BATTLE_PARTY_CHARACTERS_COUNT);
    Battle_RescaleStats(SELF(PartyMember)->slot);
    g_UIPanelTasks[SELF(PartyMember)->slot + MENU_PANEL_BATTLER_FIRST].u.battle.hp =
        g_Game.members[SELF(PartyMember)->slot].chr.hp;
    g_UIPanelTasks[SELF(PartyMember)->slot + MENU_PANEL_BATTLER_FIRST].u.battle.ap =
        g_Game.members[SELF(PartyMember)->slot].chr.ap;
    /* A restored panel can draw before its first gauge update. */
    PORT(Battle_CancelFormAnimations(&g_UIPanelTasks[SELF(PartyMember)->slot + MENU_PANEL_BATTLER_FIRST]));
    g_UIPanelTasks[SELF(PartyMember)->slot + MENU_PANEL_BATTLER_FIRST].v.gauge.hp_bar = Battle_FormGaugeWidth(
        g_Game.members[SELF(PartyMember)->slot].chr.hp, g_Game.members[SELF(PartyMember)->slot].chr.stats.max_hp);
    g_UIPanelTasks[SELF(PartyMember)->slot + MENU_PANEL_BATTLER_FIRST].v.gauge.ap_bar = Battle_FormGaugeWidth(
        g_Game.members[SELF(PartyMember)->slot].chr.ap, g_Game.members[SELF(PartyMember)->slot].chr.stats.max_ap);
    Script_Select(SELF(PartyMember)->facing + 4);
    GFX_PaletteLoad(BATTLE_ACTION_BLOCK_TABLE + (SELF(PartyMember)->slot << 6), 0);
    Battle_StartStatusFade(g_Game.members[SELF(PartyMember)->slot].chr.status);
    GFX_PaletteUploadRows();
}

/* Once the loader is ready, rebuilds the acting party battler from its template and refreshes its panel and palette. */
/* func_801E7BA0 */
MATCH void Battle_RebuildFormBattler(void) {
    PartyMember* saved;
    u8           slot;
    u8           facing;
    u8           i;

    HOOK_FUNC_VOID(HOOK_FUNC_BATTLE_REBUILD_FORM_BATTLER);
    if (!EMI_IsReady()) {
        return;
    }
    ReturnIfNull(g_BattleEffectBattler);
    ReturnIfOob(g_BattleEffectBattler->slot, BATTLE_PARTY_CHARACTERS_COUNT);
    GFX_PaletteFreeFadeTarget(&g_Game.members[g_BattleEffectBattler->slot]);
    if (g_Battle.flags & BATTLE_STATE_RELOAD_PARTY) {
        g_Battle.living_party_count = 0;
        g_Battle.party_count        = g_Battle.saved_party_count;
        for (i = 0; i < g_Battle.party_count; i++) {
            if (!(s_BattleBattlerTemplates[i].chr.status & STATUS_KO)) {
                g_Battle.living_party_count++;
            }
        }
        g_UIPanelTasks[1].v.gauge.slot = g_Battle.party_count;
        g_UIPanelTasks[1].pos.vx =
            g_BattlePartyGaugePanelX[SafeIndex(g_Battle.party_count - 1, BATTLE_PARTY_CHARACTERS_COUNT, 0u)];
        for (i = 1; i < g_Battle.party_count; i++) {
            g_BattleEffects[(u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0x11)].target.party = &g_Game.members[i];
        }
    }

    saved = SELF(PartyMember);
    SELF_SET(g_BattleEffectBattler);
    g_GameState = &g_Game.members[SELF(PartyMember)->slot];
    if (g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_ADULT ||
        g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_YOUNG) {
        g_BattleSavedFormAP          = g_Game.members[SELF(PartyMember)->slot].chr.ap;
        g_BattleSavedFormStatus      = g_Game.members[SELF(PartyMember)->slot].chr.status;
        g_BattleSavedFormDamageFlags = g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value;
        g_BattleSavedFormActionFlags = g_Game.members[SELF(PartyMember)->slot].u.turn.action_flags.value;
        g_BattleSavedFormStatus &= ~STATUS_KO;
        g_BattleSavedFormDamageFlags &= ~(BATTLER_DAMAGE_REPRISAL | BATTLER_DAMAGE_IMMUNE);
        g_BattleSavedFormActionFlags &=
            ~(BATTLER_ACTION_DRAGON_FORM | BATTLER_ACTION_ALWAYS_HITS | BATTLER_ACTION_DAMAGE_HALVED |
              BATTLER_ACTION_HOLY_RESIST_ZERO | BATTLER_ACTION_SELECTION_BONUS | BATTLER_ACTION_FIRE_RESIST_ZERO |
              BATTLER_ACTION_CHARGING | BATTLER_ACTION_DRAGON_FORM_BERSERK | BATTLER_ACTION_DRAGON_FORM_CONTROLLED |
              BATTLER_ACTION_SELECTED);
    }

    slot   = SELF(PartyMember)->slot;
    facing = g_Game.members[slot].facing;
    PORT_WHEN((s_BattleBattlerTemplates[slot].header.flags & PARTY_MEMBER_FLAG_OCCUPIED) != 0u) {
        g_Game.members[slot] = s_BattleBattlerTemplates[slot];
    }
    g_Game.members[SELF(PartyMember)->slot].header.mode  = 6;
    g_Game.members[SELF(PartyMember)->slot].header.step  = 4;
    g_Game.members[SELF(PartyMember)->slot].sub.sub_step = 4;
    g_Game.members[SELF(PartyMember)->slot].pick.vars    = 1;
    g_Game.members[SELF(PartyMember)->slot].facing       = facing;
    g_Game.members[SELF(PartyMember)->slot].scale_flag   = 2;
    g_Game.members[SELF(PartyMember)->slot].scale.x      = 0;
    g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value |= BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
    g_BattleEffects[SELF(PartyMember)->slot].pos.x.fixed =
        g_AreaEncounterPlacement.party[SELF(PartyMember)->slot].x.fixed;
    g_BattleEffects[SELF(PartyMember)->slot].pos.y.fixed =
        g_AreaEncounterPlacement.party[SELF(PartyMember)->slot].y.fixed;
    g_BattleEffects[SELF(PartyMember)->slot].pos.z.fixed = TO_COORD(Area_HeightSample(
        g_BattleEffects[SELF(PartyMember)->slot].pos.x.fixed, g_BattleEffects[SELF(PartyMember)->slot].pos.y.fixed));
    if (g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_ADULT ||
        g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_YOUNG) {
        g_Game.members[SELF(PartyMember)->slot].chr.ap     = g_BattleSavedFormAP;
        g_Game.members[SELF(PartyMember)->slot].chr.status = g_BattleSavedFormStatus;
        g_Game.members[SELF(PartyMember)->slot].chr.fatigue =
            g_SaveData.characters[g_Game.members[SELF(PartyMember)->slot].character_index].fatigue;
        g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value = g_BattleSavedFormDamageFlags;
        g_Game.members[SELF(PartyMember)->slot].u.turn.action_flags.value = g_BattleSavedFormActionFlags;
        /* Inlining a shared restore loop changes the address load at +0x180 from s1 to s0. */
        for (i = 0; i < ARRAY_COUNT(g_Game.members[0].status.stat_multipliers); i++) {
            g_Game.members[SELF(PartyMember)->slot].status.stat_multipliers[i] = 0;
        }
        Battle_RebuildPartyStats();
    }
    Battle_RefreshFormPanel();
    if (g_Battle.flags & BATTLE_STATE_RELOAD_PARTY) {
        g_SaveData.battle_ability_cursors[0][1] = g_Battle.saved_form_slot;
        g_SaveData.battle_ability_cursors[0][2] = g_Battle.saved_form_sub;
    } else {
        g_SaveData.battle_ability_cursors[SELF(PartyMember)->slot][1] = g_Battle.saved_form_slot;
        g_SaveData.battle_ability_cursors[SELF(PartyMember)->slot][2] = g_Battle.saved_form_sub;
    }
    SELF_SET(saved);
    g_Battle.flags &= ~BATTLE_STATE_RELOAD_PARTY;
    saved->header.mode++;
}

/* func_801E8558 */
MATCH void Battle_EndFormChange(void) {
    PartyMember* work;
    PartyMember* stage;
    u32          step;

    g_BattleEffectBattler->header.flags &= ~ACTOR_FLAG_HIDDEN;
    stage = g_BattleEffectBattler;
    step  = stage->scale.x;
    if (step != COORD_ONE) {
        stage->scale.x = step + 0x2000;
        return;
    }
    stage->scale_flag = 0;
    work              = g_BattleEffectBattler;
    g_Game.members[work->slot].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
    g_Game.members[work->slot].u.turn.action_flags.value &=
        ~(BATTLER_ACTION_DRAGON_FORM | BATTLER_ACTION_ABILITY_ALT_POSE | BATTLER_ACTION_DRAGON_FORM_BERSERK |
          BATTLER_ACTION_DRAGON_FORM_CONTROLLED);
    Effect_Reset();
}

/* func_801E862C */
MATCH void Battle_UpdateFormRestore(void) {
    ACTOR_RUN_MODE_HANDLER(Battle_StartFormRestore, Battle_EndFormRestore);
}

/* Rebuilds the acting party battler from its template in place and shows it again. */
/* func_801E8684 */
MATCH static void Battle_StartFormRestore(void) {
    PartyMember* saved;
    u8           i;

    saved = SELF(PartyMember);
    ReturnIfNull(g_BattleEffectBattler);
    ReturnIfOob(g_BattleEffectBattler->slot, BATTLE_PARTY_CHARACTERS_COUNT);
    SELF_SET(g_BattleEffectBattler);
    g_GameState                = &g_Game.members[SELF(PartyMember)->slot];
    SELF(PartyMember)->scale.x = 0;
    PORT_WHEN((s_BattleBattlerTemplates[SELF(PartyMember)->slot].header.flags & PARTY_MEMBER_FLAG_OCCUPIED) != 0u) {
        g_Game.members[SELF(PartyMember)->slot] = s_BattleBattlerTemplates[SELF(PartyMember)->slot];
    }
    g_Game.members[SELF(PartyMember)->slot].header.mode  = 6;
    g_Game.members[SELF(PartyMember)->slot].header.step  = 4;
    g_Game.members[SELF(PartyMember)->slot].sub.sub_step = 4;
    g_Game.members[SELF(PartyMember)->slot].pick.vars    = 1;
    g_Game.members[SELF(PartyMember)->slot].scale_flag   = 2;
    g_Game.members[SELF(PartyMember)->slot].scale.x      = 0;
    g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value |= BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
    g_BattleEffects[SELF(PartyMember)->slot].pos.x.fixed =
        g_AreaEncounterPlacement.party[SELF(PartyMember)->slot].x.fixed;
    g_BattleEffects[SELF(PartyMember)->slot].pos.y.fixed =
        g_AreaEncounterPlacement.party[SELF(PartyMember)->slot].y.fixed;
    g_BattleEffects[SELF(PartyMember)->slot].pos.z.fixed = TO_COORD(Area_HeightSample(
        g_BattleEffects[SELF(PartyMember)->slot].pos.x.fixed, g_BattleEffects[SELF(PartyMember)->slot].pos.y.fixed));
    if (g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_ADULT ||
        g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_YOUNG) {
        g_Game.members[SELF(PartyMember)->slot].chr.ap     = g_BattleSavedFormAP;
        g_Game.members[SELF(PartyMember)->slot].chr.status = g_BattleSavedFormStatus;
        g_Game.members[SELF(PartyMember)->slot].chr.fatigue =
            g_SaveData.characters[g_Game.members[SELF(PartyMember)->slot].character_index].fatigue;
        g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value = g_BattleSavedFormDamageFlags;
        g_Game.members[SELF(PartyMember)->slot].u.turn.action_flags.value = g_BattleSavedFormActionFlags;
        for (i = 0; i < ARRAY_COUNT(g_Game.members[0].status.stat_multipliers); i++) {
            g_Game.members[SELF(PartyMember)->slot].status.stat_multipliers[i] = 0;
        }
        Battle_RebuildPartyStats();
    }
    Battle_RefreshFormPanel();
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF_SET(saved);
    saved->header.mode++;
}

/* clears the work flag and, when the fade counter reaches its
 * threshold, clears the slot's paired flag words before running the shared
 * battle step; otherwise advances the counter.
 *
 * The non-volatile view of g_BattleEffectBattler is load-bearing: retail's counter store
 * sits in the return-jump delay slot, which the assembler's delay-slot
 * filling only moves for a non-volatile store.
 */
/* func_801E8D04 */
MATCH static void Battle_EndFormRestore(void) {
    u32 scale;

    g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    scale = g_BattleEffectBattler->scale.x;
    if (scale != COORD_ONE) {
        g_BattleEffectBattler->scale.x = scale + 0x2000;
        return;
    }
    g_BattleEffectBattler->scale_flag = 0;
    g_Game.members[g_BattleEffectBattler->slot].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
    g_Game.members[g_BattleEffectBattler->slot].u.turn.action_flags.value &=
        ~(BATTLER_ACTION_DRAGON_FORM | BATTLER_ACTION_ABILITY_ALT_POSE | BATTLER_ACTION_DRAGON_FORM_BERSERK |
          BATTLER_ACTION_DRAGON_FORM_CONTROLLED);
    Effect_Reset();
}

/* derives queued-slot position offsets from either the local or enemy
 * source tables and writes them into the current queued object.
 */
/* func_801E8DD8 */
MATCH void Battle_PlaceAilmentActor(void) {
    PartyMember* battler = g_BattleEffectBattler;
    s8           offset_x;
    u8           offset_y;

    if (BATTLER_IS_PLAYER(battler->slot)) {
        PartyMember* dest;
        /* Indexing with battler->slot directly loads v0 instead of v1 at +0x80. */
        s32          battler_slot;

        dest                 = SELF(PartyMember);
        offset_x             = g_BattlePanelOffsets[g_Game.members[battler->slot].chr.character_id][battler->facing].x;
        dest->screen_x.value = battler->screen_x.value + offset_x;
        if (battler->facing < 2u) {
            battler_slot = battler->slot;
            offset_y     = s_BattlePanelYOffsets[g_Game.members[battler_slot].chr.character_id * 2u];
        } else {
            battler_slot = battler->slot;
            offset_y     = s_BattlePanelYOffsets[g_Game.members[battler_slot].chr.character_id * 2u + 1];
        }
        dest->screen_y.value     = battler->screen_y.value - offset_y - 8u;
        SELF(PartyMember)->depth = g_BattleEffectBattler->depth;
    } else {
        offset_x                          = ENEMY_COMBATANT(battler->slot).panel_offset_x;
        SELF(PartyMember)->screen_x.value = battler->screen_x.value + offset_x;
        offset_y                          = ENCOUNTER_ENEMIES[ENEMY_COMBATANT(battler->slot).type].height;
        SELF(PartyMember)->screen_y.value = battler->screen_y.value - offset_y - 8u;
        SELF(PartyMember)->depth          = battler->depth;
    }
}

/* func_801E8FA8 */
MATCH u8 Battle_NextAilment(void) {
    u8  slot;
    u8  start_index;
    u16 mask;
    u8  index;

    slot = g_BattleEffectBattler->slot;
    if (BATTLER_IS_PLAYER(slot)) {
        mask = g_Game.members[slot].chr.status;
    } else {
        mask = ENEMY_COMBATANT(slot).status;
    }

    start_index = SELF(PartyMember)->param.timer;
    mask &= STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING;
    index = (start_index + 1u) & 0xFu;
    while (index != start_index) {
        if (((mask >> index) & 0x1) != 0) {
            return index;
        }
        index = (index + 1u) & 0xFu;
    }

    return SELF(PartyMember)->param.timer;
}

/* Merged from battle_panel_update.c */
/* The battle panels: party, enemy, member, event and message panels. */

static u8   Battle_CountMessageChars(u8* message);
static void Battle_DispatchPanelTaskStep(u8* scale, void* max_value, void* last_max, void* value, void* target,
                                         u8* delta, void* steps, u8* direction);
static void Battle_LightPanel(void);
static void Battle_DimPanel(void);
static void Battle_DrawMessagePanel(void);
static u8   Battle_AdvanceMessage(void);

/* func_801E9074 */
MATCH void Battle_UpdatePanel(void) {
    ModeHandlers8 handlers;

    handlers = g_BattlePanelModeHandlers;
    handlers.modes[g_UIPanelCurrent->mode]();
}

/* func_801E90FC */
MATCH void Battle_UpdatePartyPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattlePartyPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E915C */
MATCH void Battle_SlideInPartyPanel(void) {
    MenuPanelTask* panel;
    s16            y;

    panel = g_UIPanelCurrent;
    y     = panel->pos.vy;
    if (y < 0xC9) {
        panel->pos.vy = 200;
        panel->state += 1;
    } else {
        panel->pos.vy = (y - 4);
    }
    Battle_DrawPartyPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}

/* func_801E91CC */
MATCH void Battle_HoldPartyPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;

    Battle_DrawPartyPanel(panel->pos.vx, panel->pos.vy);
}

/* func_801E91FC */
MATCH void Battle_UpdateMenuRowsPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattleMenuRowsPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E925C */
MATCH static void Battle_PanelAdvanceState(void) {
    g_UIPanelCurrent->state += 1;
}

/* Per-panel (x, y) offsets of the five panels. */

/* draws the five panels at the panel position plus the per-panel offsets, then ages the panel widths or
 * advances the panel state when the first panel width has run out.
 */
/* func_801E927C */
MATCH void Battle_DrawMenuPanels(void) {
    u8 i;
    u8 size;
    u8 xoff;
    u8 yoff;

    for (i = 0; i < 5; i++) {
        size = g_Battle.panel_widths[i];
        xoff = s_BattlePanelOffsets[i].x;
        yoff = s_BattlePanelOffsets[i].y;
        UI_IconDrawCell(i, (u16)((size >> 1) + (g_UIPanelCurrent->pos.vx + xoff)),
                        (u16)((size >> 1) + (g_UIPanelCurrent->pos.vy + yoff)), (u8)(16 - size), (u8)(16 - size),
                        GFX_COLOR_NEUTRAL);
    }
    i = 0;
    if (g_Battle.panel_widths[0] == 0) {
        g_UIPanelCurrent->state++;
    } else {
        do {
            g_Battle.panel_widths[i]--;
            i++;
        } while (i < 7);
    }
}

/* func_801E9390 */
MATCH void Battle_AnimatePanels(void) {
    u8*            mode;
    s32            i;
    s32            index;
    u8             grow;
    u8             decay;
    MenuPanelTask* task;

    i    = 0;
    /* Retail materialises &g_Battle.panel_slot once before the loop and reloads the
     * byte on every iteration; a plain scalar read repeats lui plus the load. */
    mode = &g_Battle.panel_slot;
    do {
        index = i & BYTE_MASK;
        if (*mode == index) {
            grow = g_Battle.panel_widths[index];
            if (grow < 8u) {
                g_Battle.panel_widths[index] = grow + 2;
            }
        } else {
            decay = g_Battle.panel_widths[index];
            if (decay != 0) {
                g_Battle.panel_widths[index] = decay - 2;
            }
        }
        i += 1;
    } while ((i & BYTE_MASK) < 7u);
    task = g_UIPanelCurrent;
    Battle_DrawPanels(task->pos.vx, task->pos.vy);
}

/* func_801E943C */
MATCH void Battle_UpdateCommandLabelPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattleCommandLabelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E949C */
MATCH void Battle_DrawCommandLabelPanel(void) {
    if (g_BattlePanelOff == 0) {
        Battle_DrawCommandLabel(g_Battle.panel_slot);
    }
}

/* func_801E94D0 */
MATCH void Battle_UpdateEventMessagePanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattleEventMessageStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E9530 */
MATCH void Battle_EventMessageIdle(void) {
}

/* func_801E9538 */
MATCH void Battle_DrawEventPanelMessage(void) {
    u8 index;
    u8 count;

    index = g_UIPanelCurrent->v.gauge.slot;
    count = Battle_CountMessageChars(g_BattleEventSlots[index].payload);
    Battle_DrawEventPanelFrame(g_UIPanelCurrent->pos.vx - 0x10, g_UIPanelCurrent->pos.vy);
    index = g_UIPanelCurrent->v.gauge.slot;
    UI_TextDraw((g_UIPanelCurrent->pos.vx - count * 4 + 38), (g_UIPanelCurrent->pos.vy + 3),
                g_BattleEventSlots[index].text_style, 18u, g_BattleEventSlots[index].payload);
}

/* func_801E960C */
MATCH void Battle_UpdateEnemyPanel(void) {
    MenuPanelTask* panel;
    u32            slot;
    u8*            record;
    Callback       handlers[BATTLE_ENEMY_PANEL_STEP_COUNT];

    memcpy(handlers, g_BattleEnemyPanelStepHandlers, sizeof(handlers));

    handlers[g_UIPanelCurrent->state]();

    panel  = g_UIPanelCurrent;
    /* The enemy record starts at name. Direct hp and max_hp addresses change
     * the base adjustment at +0x8C from -724 to -840. */
    record = (u8*)&ENEMY_COMBATANT(panel->v.gauge.slot) + DECOMP_OFFSETOF(EnemyBattler, name);
    Battle_DispatchPanelTaskStep(&panel->v.gauge.hp_bar, record + FIELD_DELTA(EnemyBattler, name, stats.max_hp),
                                 &panel->u.battle.max_hp, &panel->u.battle.hp,
                                 record + FIELD_DELTA(EnemyBattler, name, hp), &panel->flags,
                                 &panel->u.battle.pad_08[0], &panel->v.gauge.w);

    if (Battle_SlotIsBlocked(g_UIPanelCurrent->v.gauge.slot) != 0 && g_UIPanelCurrent->flags == 0) {
        g_UIPanelCurrent->state = 3;
    }

    slot = g_UIPanelCurrent->v.gauge.slot - BATTLE_PARTY_CHARACTERS_COUNT;
    if (g_BattleEnemyBattlers[slot].hp < (g_BattleEnemyBattlers[slot].stats.max_hp >> 2)) {
        g_BattleEnemyBattlers[slot].status |= STATUS_LOW_HP;
    } else {
        g_BattleEnemyBattlers[slot].status &= ~STATUS_LOW_HP;
    }
}

/* func_801E97A8 */
MATCH void Battle_StartEnemyPanel(void) {
    MenuPanelTask* task;

    g_UIPanelCurrent->v.gauge.hp_bar = (ENEMY_COMBATANT(g_UIPanelCurrent->v.gauge.slot).hp * BATTLE_BAR_SCALE_MAX /
                                        ENEMY_COMBATANT(g_UIPanelCurrent->v.gauge.slot).stats.max_hp);
    if (ENEMY_COMBATANT(g_UIPanelCurrent->v.gauge.slot).hp != 0 && g_UIPanelCurrent->v.gauge.hp_bar == 0) {
        g_UIPanelCurrent->v.gauge.hp_bar = 1;
    }
    task                  = g_UIPanelCurrent;
    task->u.battle.hp     = ENEMY_COMBATANT(task->v.gauge.slot).hp;
    task->u.battle.max_hp = ENEMY_COMBATANT(task->v.gauge.slot).stats.max_hp;
    task->flags           = 0;
    g_UIPanelCurrent->state += 1;
}

/* func_801E9910 */
MATCH void Battle_ShowEnemyPanel(void) {
    MenuPanelTask* panel;

    panel = g_UIPanelCurrent;
    Battle_DrawEnemyNamePanel(panel->pos.vx, panel->pos.vy, panel->v.gauge.slot);
    if (g_Battle.selection_latch != 0u) {
        if (g_BattleActorTurn->command.target == g_UIPanelCurrent->v.gauge.slot) {
            Battle_LightPanel();
        }
        if ((g_BattleActorTurn->command.target & BATTLE_TARGET_ENEMY_SIDE) != 0u) {
            Battle_LightPanel();
        }
    }
}

/* positions the panel task from the selected enemy record's base and
 * value offsets, draws it, then drops the panel when the active selection slot
 * disagrees with the panel's slot.
 */
/* func_801E99AC */
MATCH void Battle_PlaceEnemyPanel(void) {
    MenuPanelTask* panel;
    u8             enemy_slot;
    s32            base;
    u8             type;
    s32            adj;
    u16            y;
    u8             slot;

    panel         = g_UIPanelCurrent;
    enemy_slot    = panel->v.gauge.slot - BATTLE_PARTY_CHARACTERS_COUNT;
    base          = g_BattleEnemyBattlers[enemy_slot].screen_x + g_BattleEnemyBattlers[enemy_slot].panel_offset_x;
    type          = g_BattleEnemyBattlers[enemy_slot].facing;
    adj           = ((type == 0) || (type == 3)) ? g_BattlePanelScrollOffsetsX[0] : g_BattlePanelScrollOffsetsX[2];
    panel->pos.vx = base + adj;
    /* FAKE: without the barrier the first address load uses a3 instead of a2. */
    FAKE_BARRIER();
    y = g_BattleEnemyBattlers[enemy_slot].screen_y + g_BattleEnemyBattlers[enemy_slot].panel_offset_y + 0xC;
    g_UIPanelCurrent->pos.vy = y;
    Battle_DrawEnemyPanel(g_UIPanelCurrent->pos.vx, (s16)y, g_UIPanelCurrent->v.gauge.slot);
    if (g_Battle.selection_latch != 0) {
        slot = g_BattleActorTurn->command.target;
        if ((slot & BATTLE_TARGET_BOTH_SIDES) == 0) {
            if (slot == g_UIPanelCurrent->v.gauge.slot) {
                return;
            }
        } else if ((slot & BATTLE_TARGET_ENEMY_SIDE) != 0) {
            return;
        }
    }
    Battle_DimPanel();
}

/* func_801E9B18 */
MATCH void Battle_UpdateMemberPanel(void) {
    StepHandlers3 handlers;
    u32           slot;
    Character*    member;

    handlers = g_BattleMemberPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
    member = &g_Game.members[g_UIPanelCurrent->v.gauge.slot].chr;
    Battle_DispatchPanelTaskStep(&g_UIPanelCurrent->v.gauge.hp_bar, &member->stats.max_hp,
                                 &g_UIPanelCurrent->u.battle.max_hp, &g_UIPanelCurrent->u.battle.hp, &member->hp,
                                 &g_UIPanelCurrent->flags, &g_UIPanelCurrent->u.battle.pad_08[0],
                                 &g_UIPanelCurrent->v.gauge.w);
    member = &g_Game.members[g_UIPanelCurrent->v.gauge.slot].chr;
    Battle_DispatchPanelTaskStep(&g_UIPanelCurrent->v.gauge.ap_bar, &member->stats.max_ap,
                                 &g_UIPanelCurrent->u.battle.max_ap, &g_UIPanelCurrent->u.battle.ap, &member->ap,
                                 &g_UIPanelCurrent->ap_extra_bar, &g_UIPanelCurrent->u.battle.pad_08[1],
                                 &g_UIPanelCurrent->v.gauge.h);

    slot = g_UIPanelCurrent->v.gauge.slot;
    if (g_Game.members[slot].chr.hp < (g_Game.members[slot].chr.stats.max_hp >> 2)) {
        g_Game.members[slot].chr.status |= STATUS_LOW_HP;
    } else {
        g_Game.members[slot].chr.status &= ~STATUS_LOW_HP;
    }
}

/* loads the active menu panel's gauge fraction and caps for both
 * bars from its entry, clamping each to one, and advances the panel.
 */
/* func_801E9CA8 */
MATCH void Battle_SetPanelGauges(void) {
    MenuPanelTask* p1;
    MenuPanelTask* p2;
    MenuPanelTask* p3;
    MenuPanelTask* p4;
    u32            slot;

    p1                 = g_UIPanelCurrent;
    p1->v.gauge.hp_bar = DivSafe(g_Game.members[p1->v.gauge.slot].chr.hp * BATTLE_BAR_SCALE_MAX,
                                 g_Game.members[p1->v.gauge.slot].chr.stats.max_hp);
    p2                 = g_UIPanelCurrent;
    slot               = p2->v.gauge.slot;
    if (g_Game.members[slot].chr.hp != 0) {
        if (p2->v.gauge.hp_bar == 0) {
            p2->v.gauge.hp_bar = 1;
            p2                 = g_UIPanelCurrent;
            slot               = p2->v.gauge.slot;
        }
    }
    p2->u.battle.hp     = g_Game.members[slot].chr.hp;
    p2->u.battle.max_hp = g_Game.members[p2->v.gauge.slot].chr.stats.max_hp;
    p2->flags           = 0;
    p3                  = g_UIPanelCurrent;
    slot                = p3->v.gauge.slot;
    if (g_Game.members[slot].chr.stats.max_ap != 0) {
        p3->v.gauge.ap_bar =
            (g_Game.members[slot].chr.ap * BATTLE_BAR_SCALE_MAX) / g_Game.members[slot].chr.stats.max_ap;
        p4   = g_UIPanelCurrent;
        slot = p4->v.gauge.slot;
        if (g_Game.members[slot].chr.ap != 0) {
            if (p4->v.gauge.ap_bar == 0) {
                p4->v.gauge.ap_bar = 1;
            }
        }
    } else {
        p3->v.gauge.ap_bar = 0;
    }
    p4                  = g_UIPanelCurrent;
    slot                = p4->v.gauge.slot;
    p4->u.battle.ap     = g_Game.members[slot].chr.ap;
    p4->u.battle.max_ap = g_Game.members[p4->v.gauge.slot].chr.stats.max_ap;
    p4->ap_extra_bar    = 0;
    g_UIPanelCurrent->state += 1;
}

/* func_801E9F18 */
MATCH void Battle_ShowMemberPanel(void) {
    if ((g_Battle.selection_latch != 0) &&
        (((Battle_SlotIsBlocked(g_UIPanelCurrent->v.gauge.slot) & BYTE_MASK) == 0) ||
         (Battle_AbilityAllowsAnyTarget() & BYTE_MASK) || (Battle_ReturnTrue() & BYTE_MASK))) {
        if (g_BattleActorTurn->command.target == g_UIPanelCurrent->v.gauge.slot) {
            Battle_LightPanel();
        }
        if ((g_BattleActorTurn->command.target & BATTLE_TARGET_PARTY_SIDE) != 0) {
            Battle_LightPanel();
        }
    }
}

/* positions the active menu panel from its entry's script offsets and
 * the cursor state, then either reports the hit to the script handler or walks
 * the panel one state down.
 */
/* func_801E9FDC */
MATCH void Battle_MovePanel(void) {
    MenuPanelTask* panel;
    u8             index;
    u8             facing;
    u8             character_id;
    u8             flags;

    panel         = g_UIPanelCurrent;
    index         = panel->v.gauge.slot;
    facing        = g_Game.members[index].facing;
    character_id  = g_Game.members[index].chr.character_id;
    panel->pos.vx = g_Game.members[index].screen_x.signed_value + g_BattlePanelOffsets[character_id][facing].x +
                    (facing == 0 || facing == 3 ? g_BattlePanelScrollOffsetsX[0] : g_BattlePanelScrollOffsetsX[2]);

    g_UIPanelCurrent->pos.vy = g_Game.members[g_UIPanelCurrent->v.gauge.slot].screen_y.value +
                               g_BattlePanelOffsets[character_id][facing].y + 12;

    if (g_Battle.selection_latch != 0) {
        flags = g_BattleActorTurn->command.target;
        if ((flags & BATTLE_TARGET_BOTH_SIDES) == 0) {
            if (flags != g_UIPanelCurrent->v.gauge.slot) {
                g_UIPanelCurrent->layer = 0;
                g_UIPanelCurrent->state -= 1;
                return;
            }
        } else if ((flags & BATTLE_TARGET_PARTY_SIDE) == 0) {
            g_UIPanelCurrent->layer = 0;
            g_UIPanelCurrent->state -= 1;
            return;
        }
    } else {
        g_UIPanelCurrent->layer = 0;
        g_UIPanelCurrent->state -= 1;
        return;
    }
    Battle_DrawMemberPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.gauge.slot);
}

/* func_801EA174 */
MATCH static void Battle_LightPanel(void) {
    g_UIPanelCurrent->layer = 1u;
    g_UIPanelCurrent->state = (g_UIPanelCurrent->state + 1u);
}

/* func_801EA1A4 */
MATCH static void Battle_DimPanel(void) {
    MenuPanelTask* task;
    MenuPanelTask* task2;
    u16            value_10;
    u16            value_12;

    task         = g_UIPanelCurrent;
    value_10     = task->u.addr.cells[0];
    value_12     = task->u.addr.cells[1];
    task->layer  = 0u;
    task2        = g_UIPanelCurrent;
    task->pos.vx = value_10;
    task->pos.vy = value_12;
    task2->state = (task2->state - 1u);
}

/* A pending drain or fill is in pixels of the old maximum. Leave the new
 * maximum for the scale step so it applies the usual rounding and cap. */
FIX_HELPER static inline void Battle_RebaseGauge(u8* scale, const u16* max_value, u16* last_max, u16* value,
                                                 const u16* target, u8* delta, u16* steps, u8* direction) {
    if (*last_max == *max_value) {
        return;
    }
    Battle_CancelGaugeAnimation(delta, steps, direction);
    *value = *target < *max_value ? *target : *max_value;
    if (*max_value == 0) {
        *last_max = 0;
        *scale    = 0;
    }
}

/* func_801EA1E0 */
MATCH static void Battle_DispatchPanelTaskStep(u8* scale, void* max_value, void* last_max, void* value, void* target,
                                               u8* delta, void* steps, u8* direction) {
    BattlePanelTaskStepHandlers local;

    PORT(Battle_RebaseGauge(scale, max_value, last_max, value, target, delta, steps, direction));
    local = g_BattlePanelTaskForwarders;
    local.steps[*direction](scale, max_value, last_max, value, target, delta, steps, direction);
}

/* The scale byte that marks a full bar. */
#define BATTLE_BAR_SCALE_FULL 0x38
/* Each step of the bar animation covers this many scale steps. */
#define BATTLE_BAR_STEP_SHIFT 4
/* The step count is rounded up to this many scale steps. */
#define BATTLE_BAR_STEP_ROUND 0xF

/* func_801EA254 */
MATCH void Battle_StepGaugeScale(u8* scale, s16* max_value, s16* last_max, s16* value, s16* target, u8* delta,
                                 s16* steps, u8* direction) {
    ReturnIfZero(*max_value);
    if (*last_max != *max_value) {
        if (*target >= *max_value) {
            *target = *max_value;
        }
        if (*value == *target) {
            *scale = (*value * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*target != 0 && *scale == 0) {
                *scale = 1;
            }
        } else {
            *scale = (*value * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*scale >= BATTLE_BAR_SCALE_FULL) {
                *scale = BATTLE_BAR_SCALE_MAX;
                *value = *target;
            }
        }
        *last_max = *max_value;
    }
    if (*value > *target) {
        if (*target == 0) {
            *delta = *scale;
            *scale = 0;
        } else {
            g_ScratchPad.cells.bytes[0] = *scale;
            *scale                      = (*target * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*target != 0 && *scale == 0) {
                *scale = 1;
            }
            *delta = g_ScratchPad.cells.bytes[0] - *scale;
        }
        *steps     = *delta >> BATTLE_BAR_STEP_SHIFT;
        *direction = 1;
    } else if (*value < *target) {
        s32 step;

        step = (*target * BATTLE_BAR_SCALE_MAX / *max_value) - (*value * BATTLE_BAR_SCALE_MAX / *max_value);
        if (step < 0) {
            step += BATTLE_BAR_STEP_ROUND;
        }
        *steps     = step >> BATTLE_BAR_STEP_SHIFT;
        *direction = 2;
    } else {
        return;
    }
    if (*steps == 0) {
        *steps = 1;
    }
    *value = *target;
}

/* func_801EA530 */
MATCH void Battle_DrainGaugeBar(u8* active_flag, s16* unused_a, s16* unused_b, s16* unused_c, s16* share, u8* budget,
                                s16* counter, u8* clear_flag) {
    s16 counter_value;
    u8  budget_value;

    counter_value = *counter;
    budget_value  = *budget;
    if (counter_value < budget_value) {
        *budget = budget_value - counter_value;
    } else {
        *budget     = 0u;
        *clear_flag = 0u;
    }
    if ((*share != 0) && (*active_flag == 0u)) {
        *active_flag = 1u;
    }
}

/* func_801EA59C */
MATCH void Battle_FillGaugeBar(u8* counter, s16* budget_max, s16* unused_a, s16* unused_b, s16* share, u8* budget,
                               s16* step, u8* clear_flag) {
    s32 limit;
    s16 step_value;
    u8  counter_value;

    if (PORT_EXPR(0, *budget_max == 0)) {
        *clear_flag = 0u;
        return;
    }
    limit         = (*share * BATTLE_BAR_SCALE_MAX) / *budget_max;
    step_value    = *step;
    counter_value = *counter;
    if (counter_value < (limit - step_value)) {
        *counter = step_value + counter_value;
    } else {
        *counter    = limit;
        *clear_flag = 0u;
    }
    if ((*share != 0) && (*counter == 0u)) {
        *counter = 1u;
    }
}

/* func_801EA650 */
MATCH void Battle_UpdateEventPanel(void) {
    StepHandlers3 handlers;
    u8            index;

    handlers = g_BattleEventPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    index = g_UIPanelCurrent->v.gauge.slot;
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4), (g_UIPanelCurrent->pos.vy + 3), g_BattleEventSlots[index].text_style,
                TEXT_LENGTH_MAX, g_BattleEventSlots[index].payload);
}

/* func_801EA728 */
MATCH void Battle_SlideInEventPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;
    s16            state = panel->pos.vy;

    if (state == 0x12) {
        panel->state++;
    } else {
        panel->pos.vy = state + 8;
    }
}

/* func_801EA76C */
MATCH void Battle_EventPanelHold(void) {
}

/* func_801EA774 */
MATCH void Battle_SlideOutEventPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;
    s16            state = panel->pos.vy;

    if (state == -0x16) {
        u8* gate = &g_Battle.outcome.event_flags;

        *gate &= ~g_BattleCurrentEvent->event_type;
        UI_PanelClear();
    } else {
        panel->pos.vy = state - 8;
    }
}

/* func_801EA7DC */
MATCH void Battle_UpdateMessagePanel(void) {
    StepHandlers4 table = g_BattleMessagePanelStepHandlers;

    table.steps[g_UIPanelCurrent->state]();
}

/* func_801EA848 */
MATCH void Battle_WaitMessage(void) {
    if (g_BattleMessageWriteIndex != g_BattleMessageReadIndex) {
        g_UIPanelCurrent->state++;
        g_BattleMessageActive = 1;
    }
}

/* func_801EA894 */
MATCH void Battle_SlideInMessagePanel(void) {
    MenuPanelTask* panel;
    s16            state;

    panel                 = g_UIPanelCurrent;
    g_BattleMessageActive = 1u;
    state                 = panel->pos.vy;
    if (state == 0x12) {
        panel->state++;
    } else {
        panel->pos.vy = state + 8;
    }
    Battle_DrawMessagePanel();
}

/* func_801EA8F4 */
MATCH void Battle_HoldMessagePanel(void) {
    s32 slot;
    u8  value;
    s8  next;

    Battle_DrawMessagePanel();
    if (((g_BattleMessages[g_BattleMessageReadIndex].flags & 0x1) != 0) && (g_PadStates[0].pressed != 0) &&
        ((Battle_AdvanceMessage() & BYTE_MASK) != 0)) {
        g_UIPanelCurrent->state = 3;
    }
    slot = g_BattleMessageReadIndex;
    if ((g_BattleMessages[slot].flags & 0x2) != 0) {
        value = g_BattleMessages[slot].record_type;
        if ((value & BYTE_MASK) != GAME_NONE) {
            next                               = value - 1;
            g_BattleMessages[slot].record_type = next;
            if (((next & BYTE_MASK) == 0) && ((Battle_AdvanceMessage() & BYTE_MASK) != 0)) {
                g_UIPanelCurrent->state = 3;
            }
        }
    }
}

/* func_801EA9FC */
MATCH void Battle_SlideOutMessagePanel(void) {
    s16 y;

    y = g_UIPanelCurrent->pos.vy;
    if (y == -22) {
        g_BattleMessageActive   = 0;
        g_UIPanelCurrent->state = 0;
    } else {
        g_UIPanelCurrent->pos.vy = y - 8;
    }
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4), (g_UIPanelCurrent->pos.vy + 3), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                g_BattleMessages[((g_BattleMessageReadIndex - 1) & 0xF)].text);
}

/* func_801EAAB8 */
MATCH static void Battle_DrawMessagePanel(void) {
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4u), (g_UIPanelCurrent->pos.vy + 3u), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                g_BattleMessages[g_BattleMessageReadIndex].text);
}

/* func_801EAB38 */
MATCH static u8 Battle_AdvanceMessage(void) {
    BATTLE_ADVANCE_MESSAGE_BODY();
}

/* func_801EAB64 */
MATCH void Battle_DoNothing(void) {
}

/* func_801EAB6C */
MATCH static u8 Battle_CountMessageChars(u8* message) {
    u8  count;
    u32 code;

    count = 0;
    code  = *message;
    while (code != 0u) {
        if (((code - 0x12u) < 2u) || (code == 0x15u)) {
            message += 1;
        }
        message += 1;
        count += 1;
        code = *message;
    }
    return count;
}
