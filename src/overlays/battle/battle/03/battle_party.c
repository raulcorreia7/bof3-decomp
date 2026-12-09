/* The party member actors: their modes and their actions. */
#include "battle_03.h"

static void Battle_DispatchPartyMode(void);
static void Battle_PartyResetToMode2(void);
static u8   Battle_IsPartyDefeated(void);
static void Battle_PartyResetWhenEffectPlaying(void);

/* func_801DECE0 */
MATCH void Battle_UpdateParty(void) {
    PartyMember* battle_work;
    PartyMember* next_battle_work;

    battle_work = g_Game.members;
    g_GameState = battle_work;
    SELF_SET(battle_work);
    Battle_DispatchPartyMode();

    next_battle_work = battle_work + 1;
    g_GameState      = next_battle_work;
    SELF_SET(next_battle_work);
    Battle_DispatchPartyMode();
    battle_work = next_battle_work + 1;

    g_Game.current = battle_work;
    SELF_SET(battle_work);
    Battle_DispatchPartyMode();
}

/* func_801DED54 */
MATCH void Battle_UpdatePartyActors(void) {
    u8 index;

    for (index = 0; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        PartyMember* battle_work;

        battle_work = &g_Game.members[index];
        g_GameState = battle_work;
        SELF_SET(battle_work);

        if ((((battle_work->header.flags & PARTY_MEMBER_FLAG_OCCUPIED) != 0)) &&
            ((battle_work->header.flags & PARTY_MEMBER_FLAG_HANDLER_BUSY) == 0u)) {
            Area_AddGridActor();
        }
    }
}

/* returns ready immediately when the local work flags allow it;
 * otherwise delegates to the first EXE-side readiness helper.
 */
/* func_801DEDE4 */
MATCH static u8 Battle_StepActorAnim(void) {
    volatile PartyMember* battle_work = g_Game.current;

    if (HAS_STATUS(*battle_work, STATUS_PARALYZED)) {
        return 1u;
    }

    if ((g_Battle.action_lock != 0u) &&
        ((battle_work->u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
        return 1u;
    }

    return Script_AnimStepLoop();
}

/* returns ready immediately when the local work flags allow it;
 * otherwise delegates to the second EXE-side readiness helper.
 */
/* func_801DEE4C */
MATCH u8 Battle_IsPartyMemberBlocked(void) {
    volatile PartyMember* battle_work = g_Game.current;

    if (HAS_STATUS(*battle_work, STATUS_PARALYZED)) {
        return 1u;
    }

    if ((g_Battle.action_lock != 0u) &&
        ((battle_work->u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
        return 1u;
    }

    return Script_AnimStepOnce();
}

/* func_801DEEB4 */
MATCH static void Battle_DispatchPartyMode(void) {
    volatile PartyMember* work = SELF(PartyMember);

    if (ACTOR_IN_USE(*work)) {
        CALL_GUEST(g_BattlePartyModeHandlers[work->header.mode])();
    }
}

/* re-arms the scratchpad work record for the battle view: sets the mode byte, clears the motion
 * accumulators, copies the pending table byte, seeds the anchor from the record's coordinates and resets the entry
 * bytes.
 */
/* func_801DEF0C */
MATCH void Battle_PartyModeInit(void) {
    volatile PartyMember* member;
    volatile PartyMember* out;
    volatile PartyMember* tail;

    member                              = SELF(PartyMember);
    member->draw_layer                  = 4;
    out                                 = SELF(PartyMember);
    member->vars[0]                     = 0;
    member->vars[1]                     = 0;
    member->vars[2]                     = 0;
    member->vars[3]                     = 0;
    member->vars[4]                     = 0;
    member->vars[5]                     = 0;
    out->facing                         = g_Battle.scroll_dir;
    SELF(PartyMember)->scale_flag       = 0;
    tail                                = SELF(PartyMember);
    COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(tail->pos.x.fixed, tail->pos.y.fixed);
    SELF(PartyMember)->rotation         = 0;
    SELF(PartyMember)->header.mode      = 2;
    SELF(PartyMember)->header.step      = 0;
    SELF(PartyMember)->sub.sub_step     = 0;
    SELF(PartyMember)->pick.variant     = 0;
}

/* func_801DEFDC */
MATCH void Battle_PartyDoNothing(void) {
}

/* stages the battle script record selected by the active battler's status flags and action state
 * into the battle script table, or arms the record already staged.
 */
/* func_801DEFE4 */
MATCH static void Battle_PartyPickAnimScript(void) {
    PartyMember* work;
    PartyMember* battler;
    u16          flags;
    u8           state;

    if (g_Battle.outcome.options & BATTLE_OPT_SKIP_VICTORY_POSE) {
        if ((g_Battle.phase.mode == BATTLE_MODE_RESULT) && BATTLE_IS_VICTORY()) {
            if (HAS_STATUS(*g_Game.current, STATUS_KO)) {
                Script_Switch(SELF(PartyMember)->facing + 0x1C, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800);
            } else {
                Script_Switch(SELF(PartyMember)->script_record, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800);
            }
            return;
        }
    } else if ((g_Battle.phase.mode == BATTLE_MODE_RESULT) && BATTLE_IS_VICTORY()) {
        if (HAS_STATUS(*g_Game.current, STATUS_KO)) {
            Script_Switch(SELF(PartyMember)->facing + 0x1C, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800);
        } else {
            Script_Switch(SELF(PartyMember)->facing + 0x20, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800);
        }
        return;
    }

    work  = g_Game.current;
    flags = work->chr.status;
    if (flags & STATUS_KO) {
        Script_Request(SELF(PartyMember)->facing + 0x1C);
        return;
    }
    if (flags & 0x800) {
        Script_Request(SELF(PartyMember)->facing + 0x30);
        return;
    }
    if (g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) {
        if (flags & STATUS_PARALYZED) {
            Script_Request(SELF(PartyMember)->facing + 0x4);
            return;
        }
        if (flags & 0x20C0) {
            Script_Request(SELF(PartyMember)->facing + 0x18);
        } else {
            Script_Request(SELF(PartyMember)->facing + 0x8);
        }
        return;
    }
    if (work->u.turn.damage_flags.value & BATTLER_DAMAGE_DEFENDING) {
        Script_Request(SELF(PartyMember)->facing + 0x14);
        return;
    }

    state = work->u.turn.command.type;
    switch (state) {
        case 0:
            if (HAS_STATUS(*g_Game.current, 0x20C0)) {
                Script_Request(SELF(PartyMember)->facing + 0x18);
            } else {
                Script_Request(SELF(PartyMember)->facing + 0x4);
            }
            return;
        case 1:
            Script_Request(SELF(PartyMember)->facing + 0x8);
            return;
        case 2:
            Script_Request(SELF(PartyMember)->facing + 0x14);
            return;
        case 4:
            battler = g_Game.current;
            if (battler->u.turn.action_flags.value & BATTLER_ACTION_ABILITY_ALT_POSE) {
                Script_Request(SELF(PartyMember)->facing + 0x38);
            } else if (D_801CA71C[battler->u.turn.command.id].mask & 0x800) {
                Script_Request(SELF(PartyMember)->facing + 0x8);
            } else {
                Script_Request(SELF(PartyMember)->facing + 0x28);
            }
            return;
        case 5:
            Script_Request(SELF(PartyMember)->facing + 0x4);
            return;
        default:
            return;
    }
}

/* func_801DF34C */
MATCH static void Battle_PartyRequestFacingAnim(void) {
    volatile PartyMember* work = g_Game.current;

    if (HAS_STATUS(*work, 0x0800u)) {
        Script_Request(SELF(PartyMember)->facing + 0x34u);
        return;
    }
    Script_Request(SELF(PartyMember)->facing + 0x10u);
}

/* advances the local battle state byte after refreshing the local and
 * global battle substates.
 */
MATCH void func_801DF3B8(void) {
    PartyMember* work;

    Battle_PartyPickAnimScript();
    Battle_StepActorAnim();
    work = SELF(PartyMember);
    work->header.mode += 1;
}

/* updates the active battler's animation: runs its state handler, eases the hurt blend bytes and recomputes
 * the sprite vector from the pose tables.
 */
/* func_801DF3F8 */
MATCH void Battle_PartyRunIdle(void) {
    PartyMember* actor;
    s32          y_pos;
    s8           offset;
    u8           mode;
    u8           slot;

    {
        PartyMember* work = SELF(PartyMember);

        CALL_GUEST(g_BattlePartyMode3StepHandlers[work->header.step])();
    }
    {
        PartyMember* work = SELF(PartyMember);

        work->tint.rgb.b = 0;
        work->tint.rgb.g = 0;
        work->tint.rgb.r = 0;
    }
    if ((g_Battle.phase.mode == BATTLE_MODE_COMMANDS) && (g_Battle.phase.step >= 2U)) {
        PartyMember* work;

        if (g_Game.current->chr.character_id != g_Game.members[g_Battle.member_index].chr.character_id) {
            offset           = -0x1E;
            work             = SELF(PartyMember);
            work->tint.rgb.b = offset;
        } else {
            offset           = 0x78;
            work             = SELF(PartyMember);
            work->tint.rgb.b = offset;
        }
        work->tint.rgb.g = offset;
        work->tint.rgb.r = offset;
    }
    if (g_Battle.phase.mode != BATTLE_MODE_RESULT) {
        PartyMember* battler = g_Game.current;

        if (HAS_STATUS(*battler, STATUS_CONFUSED)) {
            if (battler->u.turn.damage_flags.value & BATTLER_DAMAGE_UNK_11) {
                PartyMember* work = SELF(PartyMember);
                s8           level;

                slot                           = work->slot;
                level                          = g_BattleEffects[slot].arg.sway + 1;
                g_BattleEffects[slot].arg.sway = level;
                if (level < 12) {
                } else {
                    goto confuse_flip;
                }
            } else {
                PartyMember* work = SELF(PartyMember);
                s8           level;

                slot                           = work->slot;
                level                          = g_BattleEffects[slot].arg.sway - 1;
                g_BattleEffects[slot].arg.sway = level;
                if (level < -11) {
                confuse_flip:
                    g_Game.current->u.turn.damage_flags.value ^= 0x800;
                }
            }
            actor = SELF(PartyMember);
            mode  = actor->facing;
            if ((mode == 1) || (mode == 3)) {
                actor->pos.x.fixed =
                    g_BattleEffects[actor->slot].pos.x.fixed + (g_BattleEffects[actor->slot].arg.sway << 9);
            } else {
                y_pos = g_BattleEffects[actor->slot].pos.y.fixed + (g_BattleEffects[actor->slot].arg.sway << 9);
                goto store_coord_y;
            }
        }
    } else if ((g_Battle.flags & BATTLE_STATE_RELOAD_PARTY) &&
               (g_Game.current->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
        PartyMember* work = SELF(PartyMember);

        s32 x = g_AreaEncounterPlacement.origin.x.fixed;
        s32 y = g_AreaEncounterPlacement.origin.y.fixed;

        work->pos.x.fixed = x;
        work->pos.y.fixed = y;
    } else {
        actor              = SELF(PartyMember);
        actor->pos.x.fixed = g_BattleEffects[actor->slot].pos.x.fixed;
        y_pos              = g_BattleEffects[actor->slot].pos.y.fixed;
    store_coord_y:
        actor->pos.y.fixed = y_pos;
    }
    if (!(g_Game.current->u.turn.damage_flags.value & BATTLER_DAMAGE_SKIP_ACTION_STEP)) {
        Battle_StepActorAnim();
    }
}

/* func_801DF768 */
MATCH void Battle_PartyStartTargetFlash(void) {
    if ((g_Battle.selection_latch != 0u) && ((g_BattleActorTurn->command.target == SELF(PartyMember)->slot) ||
                                             ((g_BattleActorTurn->command.target & BATTLE_TARGET_PARTY_SIDE) != 0u))) {
        SELF(PartyMember)->fade.slot   = GFX_PaletteAllocFade(SELF(void), 0, 0, 0, 0);
        SELF(PartyMember)->header.step = 1u;
    }
}

/* writes the shared sprite value into the selected 0xC-byte palette fade
 * row, then restarts the stance when the enemy re-selected it and the step
 * byte is set.
 */
/* func_801DF7EC */
MATCH void Battle_PartyRunTargetFlash(void) {
    s32          offset;
    PaletteFade* entry;
    u8           sprite;
    u8           value;

    offset                                     = SELF(PartyMember)->fade.slot * sizeof(PaletteFade);
    entry                                      = (PaletteFade*)((u8*)g_PaletteFades + offset);
    sprite                                     = g_Battle.blink;
    entry->offset.b                            = sprite;
    entry->offset.g                            = sprite;
    *((u8*)&g_PaletteFades->offset.r + offset) = sprite;
    if ((g_Battle.selection_latch == 0) || (((value = g_BattleActorTurn->command.target) != SELF(PartyMember)->slot) &&
                                            ((value & BATTLE_TARGET_PARTY_SIDE) == 0))) {
        GFX_PaletteFreeFade(SELF(PartyMember)->fade.slot);
        SELF(PartyMember)->header.step = 0;
    }
}

/* selects the next local-state handler from one of two tables and
 * calls it immediately.
 */

/* func_801DF8AC */
MATCH void Battle_PartyRunCharacterStep(void) {
    PartyMember* battle_work = g_Game.current;
    Callback     handler;

    if ((battle_work->u.turn.action_flags.volatile_value & BATTLER_ACTION_DRAGON_FORM_QUEUED) != 0u) {
        handler = CALL_GUEST(g_BattlePartyDragonFormCharacterHandlers[0]);
    } else {
        handler = CALL_GUEST(g_BattlePartyCharacterStepHandlers[battle_work->chr.character_id]);
    }

    handler();
}

/* loads the active work area's two sprite bytes from either the queued
 * battler table or the current battler table, queues the palette step and
 * advances the area's phase.
 */
/* func_801DF914 */
MATCH void Battle_PartyStartCharacterAnim(void) {
    PartyMember* current;
    PartyMember* work;
    u8*          selector;

    current = g_Game.current;
    if ((current->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) != 0) {
        selector                    = &g_Battle.dragon_form;
        SELF(PartyMember)->arg.vars = *(u8*)((u8*)&D_801EB198 + *selector);
        SELF(PartyMember)->timer    = *(u8*)((u8*)&D_801EB198 + *selector);
    } else {
        SELF(PartyMember)->arg.vars = *(u8*)((u8*)&s_BattleCharacterSprites + current->chr.character_id);
        SELF(PartyMember)->timer    = *(u8*)((u8*)&s_BattleCharacterSprites + g_Game.current->chr.character_id);
    }
    Script_Request((SELF(PartyMember)->facing + 0xC) & BYTE_MASK);
    Battle_StepActorAnim();
    work              = SELF(PartyMember);
    work->header.mode = work->header.mode + 1;
}

/* func_801DFA1C */
MATCH void Battle_PartyRunTaskStep(void) {
    SYS_DISPATCH_TASK_CELL(g_BattleTaskStepHandlers, step, SELF(void));
}

/* func_801DFA60 */
MATCH void Battle_PartyPlayStrikeSEAfterAnim(void) {
    PartyMember* work;
    u16*         gate;
    u8           count;
    u8           chance;

    Battle_IsPartyMemberBlocked();
    work            = SELF(PartyMember);
    count           = work->arg.count - 1;
    work->arg.count = count;
    if (count == 0) {
        if ((Battle_RollDeathTouch() & BYTE_MASK) == 0) {
            chance = g_Game.current->chr.stats.critical_chance;
            if ((RANDOM_PERCENT()) < chance) {
                gate = &g_Battle.flags;
                *gate |= 0x80;
                Battle_PlayEffectSE(3);
            } else {
                Battle_PlayEffectSE(2);
            }
        } else {
            Battle_PlayEffectSE(3);
        }
        Battle_PlayEffectSE(4);
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801DFB64 */
MATCH void Battle_PartyEndStrike(void) {
    volatile u16* gate;
    u16           half;

    if (Battle_IsPartyMemberBlocked() != 0u) {
        gate = &g_Battle.flags;
        if ((*gate & BATTLE_STATE_CRITICAL) != 0u) {
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2);
        }
        Battle_MarkDamaged(g_Battle.target_selector);
        half        = (*gate | BATTLE_STATE_EFFECT_PLAYING);
        *(u16*)gate = half;
        Battle_PartyResetToMode2();
    }
}

/* func_801DFBDC */
MATCH void Battle_PartyRunHit(void) {
    CALL_GUEST(g_BattlePartyHitStepHandlers[SELF(PartyMember)->header.step])();
}

MATCH void func_801DFC20(void) {
    volatile PartyMember* work;
    PartyMember*          scratch_work;

    g_Game.current->u.turn.saved_script_record = SELF(PartyMember)->script_record;
    scratch_work                               = SELF(PartyMember);
    work                                       = g_Game.current;
    work->saved_script_pc                      = scratch_work->script_pc;
    scratch_work->pick.variant                 = 0;
    SELF(PartyMember)->header.step             = 1;
}

/* func_801DFC70 */
MATCH void Battle_PartyRunDamage(void) {
    CALL_GUEST(g_BattlePartyDamageStepHandlers[SELF(PartyMember)->sub.sub_step])();
}

/* FAKE: a second symbol forces the separate %hi/%lo load retail has. */
/* FAKE: non-volatile alias of g_Battle.action_type for the closing action-type test;
 * LOBU keeps the byte's address live in s0 across the calls (82.97%). */

/* resolves the active party record's step: clears its 0x118 result cells,
 * stages its stat block at g_BattleCalcStats[0], runs the step for the current action type,
 * applies the 0x11C and 0x11E cells, marks a knockout at zero hp, then
 * advances the step.
 */
/* func_801DFCB4 */
MATCH void Battle_PartyDamageStart(void) {
    PartyMember* self;
    PartyMember* stats_work;
    PartyMember* lock_work;
    PartyMember* hit_work;
    PartyMember* tail_work;
    PartyMember* check_work;
    u8           slot;
    u8           action_type;
    s16*         pending;
    u16*         flags;

    g_Battle.wake_cure_flags                                            = 0;
    g_Battle.pending_status                                             = 0;
    slot                                                                = SELF(PartyMember)->slot;
    self                                                                = g_GameState;
    g_Battle.actor_self                                                 = SELF(PartyMember);
    g_Battle.target_record                                              = &self->u.turn;
    g_Battle.target                                                     = slot;
    /* Plain pointer stores, not field stores: retail keeps each one ahead
     * of the next g_Battle.target_record reload. */
    *(s16*)((u8*)self + DECOMP_OFFSETOF(PartyMember, u.turn.hp_change)) = 0;
    *(s16*)((u8*)g_Battle.target_record + 6)                            = 0;
    *((u8*)g_Battle.target_record + 8)                                  = 0;
    g_BattleCalcStats[0]                                                = g_Game.current->chr.stats;
    stats_work                                                          = g_Game.current;
    if (HAS_STATUS(*stats_work, 0x800)) {
        D_801EC2EE = 1;
    }
    if (stats_work->u.turn.damage_flags.value & BATTLER_DAMAGE_EXAMINING) {
        D_801EC303 = (D_801EC303 + 25 >= 100) ? 100 : D_801EC303 + 25;
    }
    switch (LOBU(g_Battle.action_type)) {
        case BATTLE_ACTION_ATTACK:
            g_Battle.target_record->hp_change = Battle_ApplyDamage(g_Battle.active_battler, g_Battle.target);
            break;
        case BATTLE_ACTION_ABILITY:
        case BATTLE_ACTION_ITEM:
            Battle_ApplyQueuedHit();
            break;
    }
    lock_work = g_Game.current;
    if ((lock_work->u.turn.target_flags & BATTLE_HIT_HP) && lock_work->u.turn.hp_change == 0) {
        SELF(PartyMember)->header.step = 3;
        return;
    }
    if (!(g_Game.current->u.turn.damage_flags.value & BATTLER_DAMAGE_ROW_PRESENT)) {
        switch (LOBU(g_Battle.action_type)) {
            case BATTLE_ACTION_ITEM:
                if (!(Item_GetFlags(g_Battle.action_id >> 8, g_Battle.action_id & BYTE_MASK) &
                      ITEM_TARGET_ENEMY_DEFAULT)) {
                    Battle_PartyRequestFacingAnim();
                }
                break;
            case BATTLE_ACTION_ABILITY:
                if (!(g_Abilities[g_Battle.action_id].targeting_flags & ABILITY_TARGET_FLAG_NO_HIT_REACT)) {
                    Battle_PartyRequestFacingAnim();
                }
                break;
            case BATTLE_ACTION_ATTACK:
                Battle_PartyRequestFacingAnim();
                break;
        }
    }
    hit_work = g_GameState;
    if (hit_work->u.turn.target_flags & BATTLE_HIT_HP) {
        Battle_QueueAction(hit_work->u.turn.hp_change, SELF(PartyMember)->slot);
        hit_work = g_Game.current;
    }
    if (hit_work->u.turn.target_flags & BATTLE_HIT_AP) {
        Battle_QueueActionEffect(hit_work->u.turn.ap_change, SELF(PartyMember)->slot);
    }
    pending   = &g_Battle.pending_status;
    tail_work = g_Game.current;
    tail_work->chr.status |= *pending;
    *pending = 0;
    if (tail_work->u.turn.hp_change > 0) {
        if (tail_work->chr.hp == 0) {
            if (tail_work->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) {
                tail_work->chr.status |= STATUS_KO;
            } else {
                tail_work->chr.status = STATUS_KO;
            }
            if (!(g_Game.current->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                Battle_PlayEffectSE(1);
            }
            GFX_PaletteFreeFadeTarget(SELF(void));
        } else {
            Battle_PlayEffectSE(0);
        }
    }
    check_work = g_Game.current;
    if (check_work->u.turn.hp_change < 0 || check_work->u.turn.ap_change < 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 6));
    }
    if (!(g_Battle.flags & BATTLE_STATE_DAMAGE_APPLIED)) {
        action_type = g_BattleActionType_nv;
        if (action_type == BATTLE_ACTION_ATTACK) {
            Battle_PlayActionSound();
            Battle_StartHitEffect();
        }
        if (g_BattleActionType_nv == BATTLE_ACTION_ABILITY && (D_801CA71C[g_Battle.action_id].mask & 0x800)) {
            Battle_PlayActionSound();
            Battle_StartHitEffect();
        }
        flags = &g_Battle.flags;
        *flags &= ~0x80;
    }
    Battle_StepActorAnim();
    SELF(PartyMember)->sub.sub_step += 1;
}

/* func_801E019C */
MATCH void Battle_PartyWaitHitAnim(void) {
    if (Script_AnimStepOnce() != 0u) {
        SELF(PartyMember)->sub.sub_step += 1u;
        if (!HAS_STATUS(*g_Game.current, STATUS_PARALYZED)) {
            Battle_PartyPickAnimScript();
        }
    }
}

/* FAKE: LOBU reads g_Battle.action_type without the volatile `andi` retail does not carry;
 * the plain volatile name does not match.
 */

/* runs the queued step: while not retreating and the enemy's spin flag is set it clears the gate and arms
 * the retreat; otherwise it re-arms the gate from the type and flag records and reseeds the step and tint fields.
 */
/* func_801E020C */
MATCH void Battle_PartyDamageEnd(void) {
    PartyMember* work;

    Battle_IsPartyMemberBlocked();
    work = SELF(PartyMember);
    if ((work->header.step != 3) && (HAS_STATUS(*g_Game.current, STATUS_KO))) {
        /* FAKE: half pointer; the direct global scores 97.37%. */
        u16* half;
        half = &g_Battle.flags;
        *half &= ~BATTLE_STATE_REPRISAL_PENDING;
        SELF(PartyMember)->header.mode = 6;
        SELF(PartyMember)->header.step = 4;
    } else {
        /* FAKE: half pointer; the direct global scores 82.24%. */
        u16* half;
        half = &g_Battle.flags;
        if ((*half & BATTLE_STATE_REPRISAL_PENDING) == 0) {
            if ((g_Battle.target_selector & BATTLE_TARGET_BOTH_SIDES) == 0) {
                if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ATTACK) {
                    if ((Battle_CanPartyReprisal() & BYTE_MASK) != 0) {
                        *half |= BATTLE_STATE_REPRISAL_PENDING;
                    }
                }
                if ((LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) &&
                    ((D_801CA71C[g_Battle.action_id].mask & 0x800) != 0) &&
                    ((Battle_CanPartyReprisal() & BYTE_MASK) != 0) &&
                    ((g_Abilities[g_Battle.action_id].targeting_flags & ABILITY_TARGET_FLAG_ALL) == 0)) {
                    g_Battle.flags |= BATTLE_STATE_REPRISAL_PENDING;
                }
            }
        } else {
            *half = (*half & ~BATTLE_STATE_REPRISAL_PENDING) | BATTLE_STATE_REPRISAL_DONE;
        }
        Battle_ClearSlotPending(SELF(PartyMember)->slot);
        g_Game.current->u.turn.damage_flags.value &=
            ~(BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 | BATTLER_DAMAGE_TAKEN);
        if ((Battle_IsPartyDefeated() & BYTE_MASK) != 0) {
            /* FAKE: flag pointer; the direct store scores 97.37%. */
            volatile u8* flag;
            flag = &g_Battle.outcome.result;
            *flag |= 1;
        }
        g_Game.current->u.turn.damage_flags.value &= ~BATTLER_DAMAGE_ROW_PRESENT;
        SELF(PartyMember)->header.mode = 2;
        SELF(PartyMember)->header.step = 0;
    }
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801E046C */
MATCH void Battle_PartyRunRecoil(void) {
    CALL_GUEST(g_BattlePartyRecoilStepHandlers[SELF(PartyMember)->sub.sub_step])();
}

/* func_801E04B0 */
MATCH void Battle_PartyRecoilStart(void) {
    PartyMember* enemy_work;
    PartyMember* member;

    enemy_work = g_Game.current;
    if (HAS_STATUS(*enemy_work, STATUS_KO)) {
        SELF(PartyMember)->sub.sub_step = 2;
        SELF(PartyMember)->timer        = 0;
        return;
    }
    member                                                                       = SELF(PartyMember);
    *(u16*)(((uptr)enemy_work + DECOMP_OFFSETOF(PartyMember, u.turn.hp_change))) = 0;
    member->vars[0]                                                              = 0;
    member->vars[1]                                                              = -0x2000;
    Effect_RotatePosition(member);
    SELF(PartyMember)->timer = 4;
    Battle_IsPartyMemberBlocked();
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 5));
    SELF(PartyMember)->sub.sub_step += 1;
}

/* func_801E0554 */
MATCH void Battle_PartyRecoilSlide(void) {
    Battle_AdvanceCoords(Battle_IsPartyMemberBlocked);
}

/* on expiry, runs a flagged response or queues a work slot and
 * increments the active step; otherwise subtracts its deltas, decrements the
 * countdown and runs the next step.
 */
/* func_801E05EC */
MATCH void Battle_PartyRecoilApply(void) {
    u32          slot;
    PartyMember* member;
    PartyMember* increment_work;
    PartyMember* battle;

    member = SELF(PartyMember);
    if (member->timer == 0) {
        battle = g_Game.current;
        if (battle->u.turn.target_flags & BATTLE_HIT_HP_LANDED) {
            Battle_QueueAction(battle->u.turn.hp_change, member->slot);
        } else {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 1U) & BYTE_MASK;
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].detail.label = 3;
            g_BattleEffects[slot].palette      = 0;
        }
        increment_work               = SELF(PartyMember);
        increment_work->sub.sub_step = increment_work->sub.sub_step + 1;
        return;
    }
    {
        u8  countdown;
        s32 position_x;
        /* FAKE: pin x delta to a1. */
        FAKE_REG(s32, delta_x, "a1");
        /* FAKE: pin y position to v1. */
        FAKE_REG(s32, position_y, "v1");
        /* FAKE: pin y delta to a2. */
        FAKE_REG(s32, delta_y, "a2");

        /* FAKE: volatile byte view keeps the reload separate from the branch
         * test load. */
        countdown           = FAKE_VOLATILE(u8, member->timer);
        position_x          = member->pos.x.fixed;
        delta_x             = member->vars[0];
        position_y          = member->pos.y.fixed;
        delta_y             = member->vars[1];
        countdown           = countdown - 1;
        position_x          = position_x - delta_x;
        position_y          = position_y - delta_y;
        member->pos.x.fixed = position_x;
        member->pos.y.fixed = position_y;
        member->timer       = countdown;
    }
    Battle_IsPartyMemberBlocked();
}

/* func_801E06EC */
MATCH void Battle_PartyRecoilWaitAnim(void) {
    volatile PartyMember* work = SELF(PartyMember);
    volatile PartyMember* battle_work;

    work->sub.sub_step += 1;
    battle_work = g_Game.current;
    if (!HAS_STATUS(*battle_work, STATUS_PARALYZED)) {
        Battle_PartyPickAnimScript();
    }
}

/* func_801E0744 */
MATCH void Battle_PartyRunKnockout(void) {
    CALL_GUEST(g_BattlePartyKnockoutStepHandlers[SELF(PartyMember)->sub.sub_step])();
}

/* func_801E0788 */
MATCH void Battle_PartyKnockoutStart(void) {
    PartyMember* w;
    PartyMember* w2;
    u32          flags;
    s32          i;
    u16*         half;
    u16*         half2;

    Battle_RestoreQueuedItem(SELF(PartyMember)->slot);
    Battle_CancelTurn(SELF(PartyMember)->slot);
    w = g_Game.current;
    if (w->u.turn.damage_flags.value & BATTLER_DAMAGE_WILLPOWER_SURVIVED) {
        SELF(PartyMember)->arg.count    = 30;
        SELF(PartyMember)->sub.sub_step = 1;
        SELF(PartyMember)->pick.variant = 0;
    } else if (w->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) {
        half = &g_Battle.flags;
        if ((*half & BATTLE_STATE_INFLUENCE) && (g_Battle.influence_battler == SELF(PartyMember)->slot)) {
            *half &= 0xBFFF;
        }
        SELF(PartyMember)->sub.sub_step = 4;
    } else if (w->chr.equip.accessories[0] == ACCESSORY_SOUL_GEM) {
        g_SaveData.characters[w->character_index].equip.accessories[0] = ACCESSORY_NOTHING;
        SELF(PartyMember)->arg.count                                   = 30;
        SELF(PartyMember)->sub.sub_step                                = 3;
    } else if (w->chr.equip.accessories[1] == ACCESSORY_SOUL_GEM) {
        g_SaveData.characters[w->character_index].equip.accessories[1] = ACCESSORY_NOTHING;
        SELF(PartyMember)->arg.count                                   = 30;
        SELF(PartyMember)->sub.sub_step                                = 6;
    } else if (w->chr.equip.armor == ARMOR_MANLY_CLOTHES) {
        g_SaveData.characters[w->character_index].equip.armor = ARMOR_NOTHING;
        SELF(PartyMember)->arg.count                          = 30;
        SELF(PartyMember)->sub.sub_step                       = 5;
    } else {
        g_Battle.living_party_count -= 1;
        for (i = 0; (u8)i < 8; i++) {
            g_Game.current->status.stat_multipliers[(u8)i] = 0;
        }
        w2                 = g_Game.current;
        w2->u.turn.counter = 0;
        w2->u.turn.action_flags.value &=
            ~(BATTLER_ACTION_ALWAYS_HITS | BATTLER_ACTION_DAMAGE_HALVED | BATTLER_ACTION_HOLY_RESIST_ZERO |
              BATTLER_ACTION_SELECTION_BONUS | BATTLER_ACTION_FIRE_RESIST_ZERO | BATTLER_ACTION_CHARGING |
              BATTLER_ACTION_SELECTED);
        g_GameState->charge_counter        = 0;
        g_Game.current->status_counter     = 0;
        g_Game.current->focus_counter      = 0;
        g_Game.current->meditation_counter = 0;
        Battle_RescaleStats(SELF(PartyMember)->slot);
        if ((Battle_IsPartyDefeated() & BYTE_MASK) || (g_Battle.living_party_count == 0)) {
            g_Battle.outcome.result |= BATTLE_RESULT_DEFEAT;
        }
        half2 = &g_Battle.flags;
        if ((*half2 & BATTLE_STATE_INFLUENCE) && (g_Battle.influence_battler == SELF(PartyMember)->slot)) {
            *half2 &= 0xBFFF;
        }
        if (g_Game.current->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) {
            SELF(PartyMember)->sub.sub_step = 4;
        } else {
            Battle_ClearSlotPending(SELF(PartyMember)->slot);
            w = g_Game.current;
            flags =
                w->u.turn.damage_flags.value & ~(BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 | BATTLER_DAMAGE_TAKEN);
            w->u.turn.damage_flags.value    = flags & ~0x200;
            SELF(PartyMember)->header.mode  = 3;
            SELF(PartyMember)->header.step  = 0;
            SELF(PartyMember)->sub.sub_step = 0;
        }
    }
    Battle_StepActorAnim();
}

/* Refreshes the per-battler substate copies and panel positions.
 */
/* func_801E0B64 */
MATCH void Battle_RebuildPartyStats(void) {
    u8  index;
    u8  field_index;
    u8* count;
    u8* band_count;
    u8* src;
    u8* dest;

    field_index = g_Game.current->character_index;
    Char_RebuildStats(&g_SaveData.characters[field_index]);

    count = &g_BattlePartyCount;
    index = 0;
    if (*count != 0) {
        do {
            s32 offset;

            offset      = index * sizeof(PartyMember);
            dest        = g_Game.members[0].chr.name + offset;
            field_index = Battle_MemberCharIndexAt(offset);
            src         = (u8*)&g_SaveData.characters[field_index];
            dest[0x0E]  = src[0x0E];
            dest[0x0F]  = src[0x0F];
            dest[0x10]  = src[0x10];
            dest[0x11]  = src[0x11];
            dest[0x12]  = src[0x12];
            dest[0x13]  = src[0x13];
            memcpy(dest + 0x3C, src + 0x1C, 0x20);
            index++;
        } while (index < *count);
    }

    Battle_ApplyFormationStats();

    band_count = &g_BattlePartyCount;
    index      = 0;
    if (*band_count != 0) {
        do {
            BATTLE_COPY_MEMBER_BASE_STATS(index);
            index++;
        } while (index < *band_count);
    }

    Battle_ResetPartyStats();

    index = 0;
    if (g_BattlePartyCount != 0) {
        do {
            Battle_RescaleStats(index);
            index++;
        } while (index < g_BattlePartyCount);
    }
}

/* reports whether all active local battlers satisfy the strict ready
 * predicate used by the later queued branch.
 */
/* func_801E0E0C */
MATCH static u8 Battle_IsPartyDefeated(void) {
    u8 index;

    for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index += 1u) {
        u16 flags_80;

        if (!ACTOR_IN_USE(g_Game.members[index])) {
            continue;
        }
        flags_80 = g_Game.members[index].chr.status;
        if ((flags_80 & (STATUS_PARALYZED | STATUS_KO)) == 0u) {
            return 0u;
        }
        if ((g_Game.members[index].u.turn.damage_flags.value & BATTLER_DAMAGE_WILLPOWER_SURVIVED) != 0u) {
            return 0u;
        }
        if ((g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) != 0u) {
            return 0u;
        }
        if ((flags_80 & STATUS_KO) != 0u) {
            if (g_Game.members[index].chr.equip.accessories[0] == ACCESSORY_SOUL_GEM) {
                return 0u;
            }
            if (g_Game.members[index].chr.equip.accessories[1] == ACCESSORY_SOUL_GEM) {
                return 0u;
            }
            if (g_Game.members[index].chr.equip.armor == ARMOR_MANLY_CLOTHES) {
                return 0u;
            }
        }
    }
    return 1u;
}

/* ticks the scratch work's step counter at +0x9; on step 0 it resets the battle bar, clears the +0x80
 * re-arm flag, halves +0x8C, fills a 0x78-stride effect record (Battle_AllocEffect, flags 1 and 6), queues cue
 * 0x206 and, when g_Battle.outcome.event_flags is clear, runs the cleanup calls and advances the battle work.
 */
/* func_801E0F0C */
MATCH void Battle_PartySurviveWithOneHP(void) {
    PartyMember* spad;
    PartyMember* spad2;
    PartyMember* work;
    s32          count;
    u32          slot;
    /* FAKE: retail materializes the bar reset constant in v1. */
    FAKE_REG(s16, one, "v1");
    /* FAKE: retail materializes the +0x124 mask in a3. */
    FAKE_REG(s32, mask, "a3");

    ACTOR_COUNT_DOWN(SELF(PartyMember), count, arg.count);
    if ((count & BYTE_MASK) == 0) {
        work         = g_Game.current;
        one          = 1;
        mask         = ~4;
        work->chr.hp = one;
        work->chr.status &= ~STATUS_KO;
        work->chr.willpower >>= 1;
        work->u.turn.damage_flags.value &= mask;
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 1) & BYTE_MASK;
        spad                               = SELF(PartyMember);
        g_BattleEffects[slot].detail.label = 1;
        g_BattleEffects[slot].palette      = 6;
        spad2                              = SELF(PartyMember);
        g_BattleEffects[slot].target.party = spad;
        Script_Select((spad2->facing + 4) & BYTE_MASK);
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 6));
        if (g_Battle.outcome.event_flags == 0) {
            Battle_OpenPanel();
            Battle_SetTextPartyName(SELF(PartyMember)->slot);
            Battle_QueueScriptMessage(0, g_Game.current->chr.character_id);
        }
        SELF(PartyMember)->sub.sub_step = 2;
        Battle_StepActorAnim();
    }
}

/* Clears the active battler's pending bit and two local-work flag masks, then resets the state bytes. */
/* func_801E1050 */
MATCH void Battle_PartyEnterMode3(void) {
    PartyMember* work;

    Battle_ClearSlotPending(SELF(PartyMember)->slot);
    work                            = g_Game.current;
    work->u.turn.damage_flags.value = work->u.turn.damage_flags.value & ~(BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 |
                                                                          BATTLER_DAMAGE_TAKEN | BATTLER_DAMAGE_NUMBER);
    work->u.turn.damage_flags.value = work->u.turn.damage_flags.value & ~BATTLER_DAMAGE_ROW_PRESENT;
    SELF(PartyMember)->header.mode  = 3;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801E10C8 */
MATCH void Battle_PartyKnockoutBreakGear(void) {
    PartyMember* current;
    u32          slot;
    u32          cue;
    u8           count;
    PartyMember* owner;
    PartyMember* work;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        if (SELF(PartyMember)->sub.sub_step == 3) {
            g_Game.current->chr.equip.accessories[0] = ACCESSORY_NOTHING;
        }
        if (SELF(PartyMember)->sub.sub_step == 5) {
            g_Game.current->chr.equip.armor = ARMOR_NOTHING;
            Battle_RebuildPartyStats();
        }
        if (SELF(PartyMember)->sub.sub_step == 6) {
            g_Game.current->chr.equip.accessories[1] = ACCESSORY_NOTHING;
        }
        current = g_Game.current;
        current->chr.status &= ~STATUS_KO;
        current->chr.hp                    = current->chr.stats.max_hp;
        current->chr.willpower             = current->chr.stats.willpower;
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 1) & BYTE_MASK;
        owner                              = SELF(PartyMember);
        g_BattleEffects[slot].detail.label = 2;
        g_BattleEffects[slot].palette      = 6;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].target.party = owner;
        Script_Select((work->facing + 4) & BYTE_MASK);
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 6));
        if (g_Battle.outcome.event_flags == 0) {
            Battle_OpenPanel();
            cue = 0x3B;
            if (SELF(PartyMember)->sub.sub_step == 5) {
                cue = 0x2E;
            }
            Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(cue));
        }
        SELF(PartyMember)->sub.sub_step = 2;
        Battle_StepActorAnim();
    }
}

/* func_801E1298 */
MATCH void Battle_PartyRunKnockoutPhase(void) {
    CALL_GUEST(g_BattlePartyKnockoutPhaseHandlers[SELF(PartyMember)->pick.variant])();
}

/* when no active local damage row carries the 0x2000 flag, marks the local work word, records the work
 * pointer in the slot the route state selects and advances the work byte at 0x04.
 */
/* func_801E12DC */
MATCH void Battle_PartyKnockoutFormEnd(void) {
    PartyMember* work;
    PartyMember* slot_work;
    u8           i;
    u32          slot;

    i = 0;
    while (i < g_Battle.party_count) {
        if ((g_Game.members[i].u.turn.damage_flags.value & BATTLER_DAMAGE_FORM_EFFECT_PLAYING) != 0u) {
            return;
        }
        i++;
    }
    work = g_Game.current;
    work->u.turn.damage_flags.value |= BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
    if (work->chr.character_id == CHAR_ID_REI) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 11) & BYTE_MASK;
    } else {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 12) & BYTE_MASK;
    }
    slot_work                          = SELF(PartyMember);
    g_BattleEffects[slot].target.party = slot_work;
    slot_work->pick.variant++;
}

/* when local-work flag 0x2000 is clear, drops the 0x70 and 0x200
 * status bits, clears the active battler's pending bit, and restarts the local
 * presentation at substate 2.
 */
/* func_801E13B8 */
MATCH void Battle_PartyKnockoutRelease(void) {
    PartyMember*          work;
    volatile PartyMember* cell;
    u32                   flags;
    u32                   masked;

    work  = g_Game.current;
    flags = work->u.turn.damage_flags.value;
    if ((flags & 0x2000u) == 0u) {
        cell   = SELF(PartyMember);
        masked = flags & ~0x70u;
        masked &= ~0x200u;
        work->u.turn.damage_flags.value = masked;
        Battle_ClearSlotPending(cell->slot);
        SELF(PartyMember)->header.mode  = 2;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.variant = 0;
    }
}

/* func_801E1450 */
MATCH void Battle_PartyRunHPChange(void) {
    CALL_GUEST(g_BattlePartyHPChangeStepHandlers[SELF(PartyMember)->sub.sub_step])();
}

/* consumes the signed counter at +0x11C against the bar at +0x88: a counter not above the bar re-arms the
 * bar, otherwise it is subtracted within the +0x90 cap (a negative counter queues one cue); then dispatches the
 * +0x120 flag bits and advances the scratch work step.
 */
/* func_801E1494 */
MATCH void Battle_PartyApplyHPChange(void) {
    s16          value;
    u16          amount;
    u16          cap;
    PartyMember* entry;

    PartyMember* work;
    work  = g_Game.current;
    value = work->u.turn.hp_change;
    if (work->chr.hp <= value) {
        work->chr.status = STATUS_KO;
        work->chr.hp     = 0;
        Battle_PlayEffectSE(1);
    } else {
        if (value >= 0) {
            Battle_PlayEffectSE(0);
        } else {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 6));
        }
        entry         = g_Game.current;
        amount        = entry->chr.hp - entry->u.turn.hp_change;
        cap           = entry->chr.stats.max_hp;
        entry->chr.hp = amount;
        if (cap < amount) {
            entry->chr.hp = cap;
        }
    }
    work = g_GameState;
    if (work->u.turn.target_flags & BATTLE_HIT_HP) {
        Battle_QueueAction(work->u.turn.hp_change, SELF(PartyMember)->slot);
        work = g_Game.current;
    }
    if (work->u.turn.target_flags & BATTLE_HIT_AP) {
        Battle_QueueActionEffect(work->u.turn.ap_change, SELF(PartyMember)->slot);
    }
    Battle_StepActorAnim();
    SELF(PartyMember)->sub.sub_step = SELF(PartyMember)->sub.sub_step + 1;
}

/* func_801E15CC */
MATCH void Battle_PartyEndHPChange(void) {
    Battle_StepActorAnim();
    if (HAS_STATUS(*g_Game.current, STATUS_KO)) {
        SELF(PartyMember)->header.mode = 6;
        SELF(PartyMember)->header.step = 4;
    } else {
        Battle_ClearSlotPending(SELF(PartyMember)->slot);
        SELF(PartyMember)->header.mode = 3;
        SELF(PartyMember)->header.step = 0;
    }
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801E1670 */
MATCH void Battle_PartyRunCast(void) {
    CALL_GUEST(g_BattlePartyCastStepHandlers[SELF(PartyMember)->header.step])();
}

/* func_801E16B4 */
MATCH void Battle_PartyStartCast(void) {
    u8           state;
    PartyMember* work;

    if (EMI_IsReady() != 0) {
        work  = g_Game.current;
        state = work->u.turn.command.type;
        if (state == 4) {
            if (!(work->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                if (!(Battle_PlayVoiceLine(work->chr.character_id, g_Battle.last_action) & BYTE_MASK)) {
                    SELF(PartyMember)->arg.vars = 0x1E;
                } else {
                    goto next_step;
                }
            } else if (((g_Battle.dragon_form == state) || ((g_Battle.dragon_form - 7) < 2U)) &&
                       (Battle_PlayVoiceLine(work->chr.character_id, g_Battle.last_action) & BYTE_MASK)) {
                goto next_step;
            }
        } else {
        next_step:
            SELF(PartyMember)->arg.vars = 0;
        }
        if (!(D_801CA71C[g_Battle.action_id].mask & 0x800)) {
            work = g_Game.current;
            if (work->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) {
                SELF(PartyMember)->arg.vars = D_801EB23C[g_Battle.dragon_form];
            } else {
                SELF(PartyMember)->arg.vars = g_BattleCharacterStepIds[work->chr.character_id];
            }
            Script_Request((SELF(PartyMember)->facing + 0x2C) & BYTE_MASK);
            SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
        } else {
            SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
        }
        Battle_IsPartyMemberBlocked();
    }
}

/* counts the work area's step byte down; at expiry it requests the queued battle message, adds the
 * follow-up when the message flag allows it and advances the step byte.
 */
/* func_801E1888 */
MATCH void Battle_PartyPlayCastSE(void) {
    PartyMember* work;
    u8           count;

    work  = SELF(PartyMember);
    count = work->arg.count;
    if (count == 0) {
        Battle_PlayEffectSE(5);
        if ((g_Game.current->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) &&
            ((g_Battle.dragon_form & BYTE_MASK) != 4) && ((u32)((short)g_Battle.dragon_form - 7) >= 2)) {
            Battle_PlayEffectSE(3);
        }
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    } else {
        SELF(PartyMember)->arg.count = count - 1;
    }
    Battle_IsPartyMemberBlocked();
}

/* func_801E1938 */
MATCH void Battle_PartyAdvanceMode(void) {
    if (Battle_IsPartyMemberBlocked() != 0u) {
        SELF(PartyMember)->header.mode = (SELF(PartyMember)->header.mode + 1u);
        SELF(PartyMember)->header.step = 0u;
    }
}

/* func_801E1990 */
MATCH void Battle_PartyRunAction(void) {
    CALL_GUEST(g_BattlePartyActionStepHandlers[SELF(PartyMember)->header.step])();
    Battle_PartyResetWhenEffectPlaying();
}

/* calls the battle-readiness helper Battle_IsPartyMemberBlocked, then increments
 * byte +0x02 of the current local-work block selected by the scratchpad
 * pointer cell at 0x1F800044.
 */
/* func_801E19DC */
MATCH void Battle_PartyWaitAnimNextStep(void) {
    PartyMember* work;

    Battle_IsPartyMemberBlocked();
    work = SELF(PartyMember);
    work->header.step += 1;
}

/* func_801E1A14 */
MATCH void Battle_PartyPayCommandAP(void) {
    volatile PartyMember* work;
    u16*                  battle_flags;
    u32                   expected;

    expected = 4;
    work     = g_Game.current;
    if (work->u.turn.command.type == expected) {
        work->chr.ap = work->chr.ap - g_Battle.ap_cost;
    }
    battle_flags = &g_Battle.flags;
    *battle_flags |= 0x800;
    g_Game.current->u.turn.command.type = BATTLE_COMMAND_EXAMINE;
    if ((D_801CA71C[g_Battle.action_id].mask & 0x800u) != 0u) {
        SELF(PartyMember)->header.step += 1;
    } else {
        Battle_IsPartyMemberBlocked();
        SELF(PartyMember)->header.step = 4;
    }
}

/* func_801E1ADC */
MATCH void Battle_PartyDoNothing_801E1ADC(void) {
}

/* func_801E1AE4 */
MATCH void Battle_PartyStepAnim(void) {
    Battle_StepActorAnim();
}

/* func_801E1B04 */
MATCH void Battle_PartySetBlocked(void) {
    SELF(PartyMember)->param.timer = Battle_IsPartyMemberBlocked();
}

/* func_801E1B2C */
MATCH static void Battle_PartyResetWhenEffectPlaying(void) {
    if ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) == 0u) {
        return;
    }

    Battle_PartyResetToMode2();
}

/* func_801E1B5C */
MATCH void Battle_PartyDoNothing_801E1B5C(void) {
}

/* func_801E1B64 */
MATCH void Battle_PartyRunMode10(void) {
    CALL_GUEST(g_BattlePartyMode10StepHandlers[SELF(PartyMember)->header.step])();
}

MATCH void func_801E1BA8(void) {
    BattleEffect* slot;
    PartyMember*  work;
    PartyMember*  current;

    slot              = &g_BattleEffects[Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 5) & BYTE_MASK];
    work              = SELF(PartyMember);
    current           = g_Game.current;
    slot->screen_x    = work->screen_x.value - (s8)s_LoaderSceneBytes[current->chr.character_id * 2];
    slot->screen_y    = work->screen_y.value - (s8) * (&D_80181D99 + current->chr.character_id * 2);
    work->header.step = work->header.step + 1;
}

/* func_801E1C58 */
MATCH void Battle_PartyEnterMode2(void) {
    SELF(PartyMember)->header.mode = 2u;
    SELF(PartyMember)->header.step = 0u;
}

/* refreshes the active local work, then runs the 0x10-priority or
 * the 0x20-priority battle handler according to the +0x124 flags.
 */
MATCH void func_801E1C78(void) {
    volatile PartyMember* work;
    u32                   flags;

    Battle_PartyRequestFacingAnim();
    work  = g_Game.current;
    flags = work->u.turn.damage_flags.value;
    if ((flags & 0x10u) != 0u) {
        Battle_StepActorAnim();
    } else if ((flags & 0x20u) != 0u) {
        Battle_IsPartyMemberBlocked();
    }
}

/* func_801E1CD8 */
MATCH void Battle_PartyRunItem(void) {
    CALL_GUEST(g_BattlePartyItemStepHandlers[SELF(PartyMember)->header.step])();
}

/* func_801E1D1C */
MATCH void Battle_PartyStartItemAnim(void) {
    if (EMI_IsReady() != 0) {
        Script_Request(SELF(PartyMember)->facing + 0x24u);
        Battle_IsPartyMemberBlocked();
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801E1D88 */
MATCH void Battle_PartyEnterAction(void) {
    if ((Battle_IsPartyMemberBlocked() & BYTE_MASK) != 0u) {
        SELF(PartyMember)->header.mode = 8u;
        SELF(PartyMember)->header.step = 0u;
    }
}

/* func_801E1DD4 */
MATCH static void Battle_PartyResetToMode2(void) {
    volatile PartyMember* work;

    SELF(PartyMember)->header.mode  = 2;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
    SELF(PartyMember)->pick.variant = 0;
    Battle_ClearSlotPending(SELF(PartyMember)->slot);
    work = g_Game.current;
    work->u.turn.damage_flags.volatile_value &= ~0x200u;
    if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) == 0u) {
        work->u.turn.command.type = BATTLE_COMMAND_EXAMINE;
    }
}

/* func_801E1E7C */
MATCH void Battle_PartyRunDragonFormStep(void) {
    CALL_GUEST(g_BattlePartyDragonFormStepHandlers[SELF(PartyMember)->header.step])();
}

/* func_801E1EC0 */
MATCH void Battle_PartyStartFormEffect(void) {
    u32                   effect_slot;
    Battler*              dest;
    Battler*              src;
    volatile PartyMember* work;

    effect_slot                                           = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 15);
    dest                                                  = (Battler*)&g_BattleEffects[effect_slot & BYTE_MASK];
    src                                                   = (Battler*)&BATTLE_ACTIVE_PARTY;
    *dest                                                 = *src;
    g_BattleEffects[effect_slot & BYTE_MASK].slot_mode    = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].effect_type  = 0xF;
    g_BattleEffects[effect_slot & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].header.step  = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].sub.sub_step = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].pick.variant = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].param.timer  = effect_slot;
    g_BattleEffects[effect_slot & BYTE_MASK].target.party = SELF(PartyMember);
    SELF(PartyMember)->header.flags |= ACTOR_FLAG_HIDDEN;
    SELF(PartyMember)->arg.count      = 0x10;
    SELF(PartyMember)->timer          = 16;
    work                              = SELF(PartyMember);
    ((PartyMember*)work)->header.step = (((PartyMember*)work)->header.step + 1);
}

/* func_801E2024 */
MATCH void Battle_PartyPlayStrikeSE(void) {
    PartyMember* work;
    u16*         gate;
    u8           count;
    u8           chance;

    work            = SELF(PartyMember);
    count           = work->arg.count - 1;
    work->arg.count = count;
    if (count == 0) {
        if ((Battle_RollDeathTouch() & BYTE_MASK) == 0) {
            chance = g_Game.current->chr.stats.critical_chance;
            if ((RANDOM_PERCENT()) < chance) {
                gate = &g_Battle.flags;
                *gate |= 0x80;
                Battle_PlayEffectSE(3);
            } else {
                Battle_PlayEffectSE(2);
            }
        } else {
            Battle_PlayEffectSE(3);
        }
        Battle_PlayEffectSE(4);
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801E2120 */
MATCH void Battle_PartyEndFormEffect(void) {
    volatile PartyMember* work;
    volatile u16*         gate;
    u16                   half;

    work = SELF(PartyMember);
    if ((work->header.flags & ACTOR_FLAG_HIDDEN) == 0u) {
        gate        = &g_Battle.flags;
        half        = (*gate | BATTLE_STATE_EFFECT_PLAYING);
        *(u16*)gate = half;
        Battle_PartyResetToMode2();
    }
}
