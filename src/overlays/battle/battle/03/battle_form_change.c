/* The form change and form restore of a battler. */
#include "battle_03.h"

static u8   Battle_IsDragonFormQueued(void);
static void Battle_EndFormRestore(void);
static void Battle_StartFormRestore(void);

/* func_801E7818 */
MATCH void Battle_UpdateFormChange(void) {
    StepHandlers5 table = g_BattleFormChangeStepHandlers;

    CALL_GUEST(table.steps[SELF(PartyMember)->header.mode])();
}

/* sets the selected local record flag, advances its state, and moves
 * the shared battle work counter forward.
 */
/* func_801E7888 */
MATCH void Battle_StartFormChange(void) {
    PartyMember* work;
    u8           selection;

    selection = g_BattleEffectBattler->slot;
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
        EMI_ArchiveLoad(g_BattleDragonArchives[25][0][g_SaveData.emi_loaded_character_index]);
    } else {
        EMI_ArchiveLoad(g_BattleDragonArchives[25][1][g_SaveData.emi_loaded_character_index]);
    }
    SELF(PartyMember)->header.mode++;
}

/* func_801E7B34 */
MATCH static u8 Battle_IsDragonFormQueued(void) {
    u8 index;

    for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        if ((s_BattleBattlerTemplates[index].header.flags & 0x1u) == 0u) {
            return false;
        }
        if ((s_BattleBattlerTemplates[index].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) != 0u) {
            return true;
        }
    }
    return false;
}

/* Once the loader is ready, rebuilds the acting party battler from its template and refreshes its panel and palette. */
/* func_801E7BA0 */
MATCH void Battle_RebuildFormBattler(void) {
    PartyMember* saved;
    u8           slot;
    u8           facing;
    u8           i;
    u8*          cells;

    if (!EMI_IsReady()) {
        return;
    }
    GFX_PaletteFreeFadeTarget(&g_Game.members[g_BattleEffectBattler->slot]);
    if (g_Battle.flags & BATTLE_STATE_RELOAD_PARTY) {
        g_Battle.living_party_count = 0;
        g_Battle.party_count        = g_Battle.saved_party_count;
        for (i = 0; i < g_Battle.party_count; i++) {
            if (!(s_BattleBattlerTemplates[i].chr.status & 0x4000)) {
                g_Battle.living_party_count++;
            }
        }
        g_UIPanelTasks[1].v.gauge.slot = g_Battle.party_count;
        g_UIPanelTasks[1].pos.vx       = s_BattleBattlerStepIds[g_Battle.party_count + 0x2B];
        for (i = 1; i < g_Battle.party_count; i++) {
            g_BattleEffects[(u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0x11)].target.party = &g_Game.members[i];
        }
    }

    saved = SELF(PartyMember);
    SELF_SET(g_BattleEffectBattler);
    g_GameState = &g_Game.members[SELF(PartyMember)->slot];
    if (g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_ADULT ||
        g_Game.members[SELF(PartyMember)->slot].chr.character_id == CHAR_ID_RYU_YOUNG) {
        D_801EB4C8 = g_Game.members[SELF(PartyMember)->slot].chr.ap;
        D_801EB4CC = g_Game.members[SELF(PartyMember)->slot].chr.status;
        D_801EB4D0 = g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value;
        D_801EB4D4 = g_Game.members[SELF(PartyMember)->slot].u.turn.action_flags.value;
        D_801EB4CC &= ~0x4000;
        D_801EB4D0 &= 0xFFFE7FFF;
        D_801EB4D4 &= 0xFFF884FD;
    }

    slot                                                 = SELF(PartyMember)->slot;
    facing                                               = g_Game.members[slot].facing;
    g_Game.members[slot]                                 = s_BattleBattlerTemplates[slot];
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
        g_Game.members[SELF(PartyMember)->slot].chr.ap     = D_801EB4C8;
        g_Game.members[SELF(PartyMember)->slot].chr.status = D_801EB4CC;
        g_Game.members[SELF(PartyMember)->slot].chr.fatigue =
            g_SaveData.characters[g_Game.members[SELF(PartyMember)->slot].character_index].fatigue;
        g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value = D_801EB4D0;
        g_Game.members[SELF(PartyMember)->slot].u.turn.action_flags.value = D_801EB4D4;
        for (i = 0; i < 8; i++) {
            cells    = (u8*)&g_Game.members[SELF(PartyMember)->slot].status;
            cells[i] = 0;
        }
        Battle_RebuildPartyStats();
    }
    Battle_RescaleStats(SELF(PartyMember)->slot);
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].u.battle.hp = g_Game.members[SELF(PartyMember)->slot].chr.hp;
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].u.battle.ap = g_Game.members[SELF(PartyMember)->slot].chr.ap;
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].v.gauge.hp_bar =
        g_Game.members[SELF(PartyMember)->slot].chr.hp * 55 / g_Game.members[SELF(PartyMember)->slot].chr.stats.max_hp;
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].v.gauge.ap_bar =
        g_Game.members[SELF(PartyMember)->slot].chr.ap * 55 / g_Game.members[SELF(PartyMember)->slot].chr.stats.max_ap;
    Script_Select(SELF(PartyMember)->facing + 4);
    GFX_PaletteLoad(BATTLE_ACTION_BLOCK_TABLE + (SELF(PartyMember)->slot << 6), 0);
    Battle_StartStatusFade(g_Game.members[SELF(PartyMember)->slot].chr.status);
    GFX_PaletteUploadRows();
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

/* clears the work record's 0x40 flag and advances the step word by 0x2000 until it reaches 0x10000; on
 * completion it clears the 0x48 byte, drops the 0x2000 flag on the owner's damage row and the low suppress bits, then
 * runs the queued step.
 */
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
    u8*          cells;
    u8           i;

    saved = SELF(PartyMember);
    SELF_SET(g_BattleEffectBattler);
    g_GameState                                          = &g_Game.members[SELF(PartyMember)->slot];
    SELF(PartyMember)->scale.x                           = 0;
    g_Game.members[SELF(PartyMember)->slot]              = s_BattleBattlerTemplates[SELF(PartyMember)->slot];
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
        g_Game.members[SELF(PartyMember)->slot].chr.ap     = D_801EB4C8;
        g_Game.members[SELF(PartyMember)->slot].chr.status = D_801EB4CC;
        g_Game.members[SELF(PartyMember)->slot].chr.fatigue =
            g_SaveData.characters[g_Game.members[SELF(PartyMember)->slot].character_index].fatigue;
        g_Game.members[SELF(PartyMember)->slot].u.turn.damage_flags.value = D_801EB4D0;
        g_Game.members[SELF(PartyMember)->slot].u.turn.action_flags.value = D_801EB4D4;
        for (i = 0; i < 8; i++) {
            cells    = (u8*)&g_Game.members[SELF(PartyMember)->slot].status;
            cells[i] = 0;
        }
        Battle_RebuildPartyStats();
    }
    Battle_RescaleStats(SELF(PartyMember)->slot);
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].u.battle.hp = g_Game.members[SELF(PartyMember)->slot].chr.hp;
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].u.battle.ap = g_Game.members[SELF(PartyMember)->slot].chr.ap;
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].v.gauge.hp_bar =
        g_Game.members[SELF(PartyMember)->slot].chr.hp * 55 / g_Game.members[SELF(PartyMember)->slot].chr.stats.max_hp;
    g_UIPanelTasks[SELF(PartyMember)->slot + 13].v.gauge.ap_bar =
        g_Game.members[SELF(PartyMember)->slot].chr.ap * 55 / g_Game.members[SELF(PartyMember)->slot].chr.stats.max_ap;
    Script_Select(SELF(PartyMember)->facing + 4);
    GFX_PaletteLoad(BATTLE_ACTION_BLOCK_TABLE + (SELF(PartyMember)->slot << 6), 0);
    Battle_StartStatusFade(g_Game.members[SELF(PartyMember)->slot].chr.status);
    GFX_PaletteUploadRows();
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
    u8* slot = (u8*)g_BattleEffectBattler;
    s8  offset_x;
    u8  offset_y;
    s32 battler_slot;

    if (slot[5] < 3u) {
        PartyMember* dest;

        dest                 = SELF(PartyMember);
        offset_x             = g_BattlePanelOffsets[g_Game.members[slot[5]].chr.character_id][slot[8]].x;
        dest->screen_x.value = *(u16*)((slot + 0x2Eu)) + offset_x;
        if (slot[8] < 2u) {
            battler_slot = slot[5];
            offset_y     = s_BattlePanelYOffsets[g_Game.members[battler_slot].chr.character_id * 2u];
        } else {
            battler_slot = slot[5];
            offset_y     = D_801EB109[g_Game.members[battler_slot].chr.character_id * 2u];
        }
        dest->screen_y.value     = *(u16*)((slot + 0x30u)) - offset_y - 8u;
        SELF(PartyMember)->depth = g_BattleEffectBattler->depth;
    } else {
        battler_slot = slot[5];
        battler_slot -= 3;
        offset_x                          = g_BattleEnemyBattlers[battler_slot].panel_offset_x;
        SELF(PartyMember)->screen_x.value = *(u16*)((slot + 0x2Eu)) + offset_x;
        battler_slot                      = slot[5];
        battler_slot -= 3;
        offset_y                          = ENCOUNTER_ENEMIES[g_BattleEnemyBattlers[battler_slot].type].height;
        SELF(PartyMember)->screen_y.value = *(u16*)((slot + 0x30u)) - offset_y - 8u;
        SELF(PartyMember)->depth          = *(u16*)((slot + 0x32u));
    }
}

/* func_801E8FA8 */
MATCH u8 Battle_NextAilment(void) {
    u8* field;
    u8  start_index;
    u16 mask;
    u8  index;

    field = &g_BattleEffectBattler->slot;
    if (*field < 3) {
        mask = g_Game.members[*field].chr.status;
    } else {
        mask = ENEMY_COMBATANT(*field).status;
    }

    start_index = SELF(PartyMember)->param.timer;
    mask &= 0x58u;
    index = (start_index + 1u) & 0xFu;
    while (index != start_index) {
        if (((mask >> index) & 0x1) != 0) {
            return index;
        }
        index = (index + 1u) & 0xFu;
    }

    return SELF(PartyMember)->param.timer;
}
