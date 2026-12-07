/* The ailment actors and the battler ghosts. */
#include "battle_03.h"

static void Battle_CopyBattlerGhost(void);

/* func_801E6C84 */
MATCH void Battle_UpdateAilmentActor(void) {
    BattleAilmentStepHandlers handlers;

    handlers = g_BattleAilmentActorStepHandlers;
    if (g_Battle.phase.mode != BATTLE_MODE_RESULT) {
        g_Scripts = BATTLE_SCRIPT_TABLE;
        handlers.steps[SELF(PartyMember)->header.mode]();
        g_Scripts = AREA_SCRIPT_TABLE;
    }
}

/* func_801E6D28 */
MATCH void Battle_WaitAilment(void) {
    u8*  field;
    u16* status;
    u32  flags;
    u8   index;
    u32  slot;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_LOADING) != 0 && g_BattleEffectBattler->slot == g_Battle.active_battler) {
        return;
    }
    field = &g_BattleEffectBattler->slot;
    index = *field;
    if (index < 3U) {
        if ((Battle_SlotIsBlocked(index) & BYTE_MASK) != 0) {
            return;
        }
        field  = &g_BattleEffectBattler->slot;
        index  = *field;
        status = &g_Game.members[index].chr.status;
        flags  = *status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
    } else {
        if ((Battle_SlotIsBlocked(index) & BYTE_MASK) != 0) {
            return;
        }
        field  = &g_BattleEffectBattler->slot;
        index  = *field;
        slot   = index - 3;
        status = &g_BattleEnemyBattlers[slot].status;
        flags  = *status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
    }
    if (flags != 0) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801E6E54 */
MATCH void Battle_StartAilmentActor(void) {
    PartyMember* member;
    /* FAKE: Pin the fresh work pointer to a0. */
    FAKE_REG(PartyMember*, next, "a0");
    s32 index;
    u8  slot;

    SELF(PartyMember)->param.timer = 0;
    slot                           = Battle_NextAilment();
    index                          = slot & BYTE_MASK;
    if ((index != GAME_NONE) && (s_BattleBattlerStepIds[index] != 0xFF)) {
        SELF(PartyMember)->param.timer = slot;
        SELF(PartyMember)->unk_29      = 2;
        SELF(PartyMember)->unk_25      = 5;
        SELF(PartyMember)->unk_26      = 0xF0;
        SELF(PartyMember)->unk_24      = 0x80;
        SELF(PartyMember)->unk_27      = 0xFF;
        SELF(PartyMember)->unk_28      = 0;
        member                         = SELF(PartyMember);
        member->unk_2B                 = 0;
        next                           = SELF(PartyMember);
        member->unk_2C.value           = 1;
        next->unk_48                   = 0;
        member                         = SELF(PartyMember);
        member->scale.y                = 0x10000;
        member->scale.x                = 0x10000;
        member->vars[3]                = 0x666;
        member->vars[0]                = 0;
        member->timer                  = 60;
        Battle_PlaceAilmentActor();
        Script_Select(s_BattleBattlerStepIds[index]);
        member              = SELF(PartyMember);
        member->header.mode = (member->header.mode) + 2;
    }
}

/* func_801E6FA0 */
MATCH void Battle_RestartAilmentActor(void) {
    SELF(PartyMember)->header.mode = 0;
}

/* func_801E6FB0 */
MATCH void Battle_RunAilmentActor(void) {
    u8 slot;
    /* FAKE: enemy slot pinned to v0 so the product takes v1; pure-C best 95.10%, a 20-minute search found nothing. */
    FAKE_REG(s32, enemy_slot, "v0");
    u16 flags;
    u8  id;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_LOADING) &&
        ((g_BattleEffectBattler->slot == g_Battle.active_battler) ||
         ((LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) && ((g_Battle.action_id == ABILITY_ACCESSION) || (g_Battle.action_id == ABILITY_TEMPTATION))))) {
        SELF(PartyMember)->header.mode += 1;
        return;
    }
    if (SELF(PartyMember)->timer == 0) {
        id = Battle_NextAilment();
        if (id == GAME_NONE) {
            Effect_Reset();
            return;
        }
        SELF(PartyMember)->unk_27 = 0xFF;
        SELF(PartyMember)->timer  = 60;
        if (SELF(PartyMember)->param.timer != id) {
            Script_Select(s_BattleBattlerStepIds[id]);
            SELF(PartyMember)->param.timer = id;
        }
    } else {
        SELF(PartyMember)->timer -= 1;
    }
    slot = g_BattleEffectBattler->slot;
    if (BATTLER_IS_PLAYER(slot)) {
        flags = g_Game.members[slot].chr.status;
    } else {
        enemy_slot = slot - 3;
        flags      = g_BattleEnemyBattlers[enemy_slot].status;
    }
    if ((flags & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING)) == 0) {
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
    u8* field;
    u32 flags;
    u8  index;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) != 0) {
        field = &g_BattleEffectBattler->slot;
        index = *field;
        if (index < 3) {
            flags = g_Game.members[index].chr.status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
        } else {
            flags = ENEMY_COMBATANT(index).status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
        }
        if (flags == 0) {
            SELF(PartyMember)->header.mode = 0;
            return;
        }
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode - 1;
    }
}

/* func_801E72A8 */
MATCH void Battle_UpdateBattlerGhost(void) {
    Callback handlers[2];

    handlers[0] = Battle_CopyBattlerGhost;
    handlers[SELF(PartyMember)->header.mode]();
}

/* func_801E72F4 */
MATCH static void Battle_CopyBattlerGhost(void) {
    PartyMember* work;

    SELF(PartyMember)->header.flags = (g_BattleEffectBattler->header.flags | ACTOR_FLAG_SEMI_TRANSPARENT);
    SELF(PartyMember)->unk_48       = g_BattleEffectBattler->unk_48;

    work          = SELF(PartyMember);
    work->scale.x = g_BattleEffectBattler->scale.x;
    work->scale.y = g_BattleEffectBattler->scale.y;
    work->unk_58  = g_BattleEffectBattler->unk_58;
    work->unk_5A  = g_BattleEffectBattler->unk_5A;
    work->unk_4B  = g_BattleEffectBattler->unk_4B;

    SELF(PartyMember)->unk_4A = g_BattleEffectBattler->unk_4A;
    SELF(PartyMember)->unk_49 = g_BattleEffectBattler->unk_49;

    work         = SELF(PartyMember);
    work->unk_4C = g_BattleEffectBattler->unk_4C;
    work->unk_50 = g_BattleEffectBattler->unk_50;
    work->unk_54 = g_BattleEffectBattler->unk_54;
    work->unk_27 = g_BattleEffectBattler->unk_27;

    SELF(PartyMember)->unk_28 = g_BattleEffectBattler->unk_28;
    SELF(PartyMember)->unk_2A = g_BattleEffectBattler->unk_2A;

    work              = SELF(PartyMember);
    work->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    work->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    work->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;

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
    BattleAilmentStepHandlers handlers;

    handlers = g_BattleAilmentModeStepHandlers;
    handlers.steps[SELF(PartyMember)->header.mode]();
}

/* func_801E7528 */
MATCH void Battle_GhostStart(void) {
    u8* work;

    g_BattleEffectBattler->unk_48 = 2;
    work                          = *(void**)(SP(0x44u)) + 1;
    *work                         = (*work + 1);
}

/* func_801E7558 */
MATCH void Battle_GhostWait(void) {
    Battle_DrainWorkCounter();
}

/* func_801E75B0 */
MATCH void Battle_GhostLoad(void) {
    u32 slot;

    if (g_BattleEffectBattler->unk_2C.value == 0) {
        slot = EMI_SLOT_REIU00;
        if (((u8*)g_BattleEffectBattler)[8] < 2u) {
            slot = EMI_SLOT_REID00;
        }
    } else {
        slot = EMI_SLOT_REIU01;
        if (((u8*)g_BattleEffectBattler)[8] < 2u) {
            slot = EMI_SLOT_REID01;
        }
    }
    EMI_ArchiveLoad(slot);
    SELF(PartyMember)->header.mode++;
}

/* Action values, one u16 per 0x140-byte battler row. */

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
        work->unk_48                                    = 0;
        index                                           = g_BattleEffectBattler->slot;
        value                                           = g_Game.members[index].u.turn.damage_flags.value & ~BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
        g_Game.members[index].u.turn.damage_flags.value = value;
        Effect_Reset();
    }
}
