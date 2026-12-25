#include "battle_03.h"
#include "hooks/mods.h"
#include "platform/seams.h"

/* The command phase: the command menu, its panel and the party member order. */

/* func_801D1C54 */
MATCH void Battle_UpdateCommands(void) {
    g_BattleCommandStepHandlers[g_Battle.phase.step]();
}

/* func_801D1C90 */
MATCH void Battle_StartCommands(void) {
    s32 index = 0;
    Battle_ClearTurnRecords();
    Battle_BuildCommandOrder();
    g_Battle.command_count = index;
    if (g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) {
        Battle_QueueAttackCommands();
        g_Battle.phase.mode = BATTLE_MODE_TURN_SETUP;
        return;
    }
    Battle_StartBattlerGhosts();
    g_Battle.phase.step++;
}

/* Starts the next queued battler: walks the live battler cursors, arms the
 * first one whose row is idle and queues its action step. */
/* func_801D1D10 */
MATCH void Battle_NextCommandMember(void) {
    /* Direct member and step stores add a second base and move the branch at +0x18. */
    enum {
        COUNT           = DECOMP_OFFSETOF(BattleState, command_count),
        SELECTION       = DECOMP_OFFSETOF(BattleState, selection),
        MEMBER_DISTANCE = COUNT - DECOMP_OFFSETOF(BattleState, member_index),
        STEP_DISTANCE   = COUNT - DECOMP_OFFSETOF(BattleState, phase.step),
        MODE_DISTANCE   = SELECTION - DECOMP_OFFSETOF(BattleState, phase.mode),
        PHASE_DISTANCE  = SELECTION - DECOMP_OFFSETOF(BattleState, phase.step)
    };

    u8* state;
    s8* cursor;
    s8* slot;
    u8  mode;
    u8  index;

    if (EMI_IsReady() != 0) {
        cursor = (s8*)&g_Battle + COUNT;
        if (*cursor == 0) {
            g_PadStates[0].held = 0;
        }
        if (*cursor < BATTLE_PARTY_CHARACTERS_COUNT) {
            slot = cursor;
            for (; *slot < BATTLE_PARTY_CHARACTERS_COUNT; (*slot)++) {
                index = g_Battle.command_order[*slot];
                if (index != GAME_NONE) {
                    slot[-MEMBER_DISTANCE] = index;
                    if (!HAS_STATUS(g_Game.members[index], STATUS_CONFUSED) &&
                        !(g_Game.members[index].u.turn.action_flags.value &
                          (BATTLER_ACTION_DRAGON_FORM_QUEUED | BATTLER_ACTION_CHARGING |
                           BATTLER_ACTION_DRAGON_FORM_BERSERK))) {
                        g_BattleMessageSlot = &g_Game.members[index];
                        g_BattleActorTurn   = &g_Game.members[index].u.turn;
                        Battle_ShowMessage(&g_Game.members[index]);
                        slot[-STEP_DISTANCE] += 1;
                        g_UIPanelTasks[4].state = 1;
                        g_UIPanelTasks[3].state = 1;
                        g_UIPanelTasks[2].state = 1;
                        return;
                    }
                }
            }
        }
        state = (u8*)&g_Battle + SELECTION;
        /* FAKE: folding this base adds two instructions and moves the branch at +0x18. */
        FAKE_OPAQUE(state);
        *state                   = 0;
        g_Battle.cursor.gene.row = 0;
        mode                     = state[-MODE_DISTANCE];
        g_Battle.step_counter    = 0xE;
        state[-PHASE_DISTANCE]   = 0;
        state[-MODE_DISTANCE]    = mode + 1;
    }
}

/* Reads the pad on the command menu: cancel steps back to the previous member's command,
 * confirm or a second press of the same entry opens it, select opens the party panels. */
/* func_801D1E8C */
MATCH void Battle_ReadCommandMenu(void) {
    PartyMember* member;
    u32          damage_flags;
    s8           count;
    s8           i;

    if (g_Battle.selection != 0) {
        g_Battle.selection--;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) && ((s8)g_Battle.command_count != 0)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.phase.step -= 1;
        count                  = g_Battle.command_count - 1;
        g_Battle.command_count = count;
        member                 = &g_Game.members[g_Battle.command_order[count]];
        g_BattleMessageSlot    = member;
        member->header.mode    = 2;
        member->u.turn.action_flags.value &= ~BATTLER_ACTION_ABILITY_ALT_POSE;
        if (g_BattleMessageSlot->u.turn.command.type == BATTLE_COMMAND_ITEM) {
            damage_flags = g_BattleMessageSlot->u.turn.damage_flags.value;
            if (!(damage_flags & BATTLER_DAMAGE_UNK_14)) {
                Battle_RestoreItem(g_BattleMessageSlot->u.turn.choice, g_BattleMessageSlot->u.turn.command.id);
            } else {
                g_BattleMessageSlot->u.turn.damage_flags.value = damage_flags & ~BATTLER_DAMAGE_UNK_14;
            }
        }
        g_BattleMessageSlot->u.turn.damage_flags.value = 0;
        g_BattleMessageSlot->u.turn.command.type       = BATTLE_COMMAND_EXAMINE;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (((u32)(g_Battle.panel_slot - 2) < 2U) &&
            (g_BattleActorTurn->action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_UIPanelTasks[3].state = 2;
        g_UIPanelTasks[2].state = 2;
        g_Battle.phase.step += 2;
        g_Battle.phase.sub_step = g_Battle.panel_slot;
        return;
    }
    if (g_PadStates[0].held & PADselect) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_UIPanelTasks[2].state = 2;
        g_UIPanelTasks[1].state = 2;
        g_UIPanelTasks[3].state = 2;
        Battle_DrawPanels(g_UIPanelTasks[2].pos.vx, g_UIPanelTasks[2].pos.vy);
        Battle_DrawCommandLabel((u32)g_Battle.panel_slot);
        Battle_DrawPartyPanel((s32)g_UIPanelTasks[1].pos.vx, (s32)g_UIPanelTasks[1].pos.vy);
        g_Battle.phase.step += 1;
        return;
    }
    if (g_PadStates[0].held & (INPUT_DIRECTIONAL | PADL1 | PADR1)) {
        for (i = 5; i >= 0; i--) {
            if (g_PadStates[0].held & g_BattleCommandButtons[i]) {
                if (g_PadStates[0].pressed & g_BattleCommandButtons[i]) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                    if (g_Battle.cursor.panel_entry == i + 1) {
                        if (g_Battle.selection != 0) {
                            if ((u8)(i - 1) < 2 &&
                                (g_BattleActorTurn->action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                                g_Battle.selection          = 0;
                                g_Battle.cursor.panel_entry = 0;
                                return;
                            }
                            g_UIPanelTasks[2].state = g_UIPanelTasks[3].state = 2;
                            g_Battle.phase.step += 2;
                            g_Battle.phase.sub_step = g_Battle.panel_slot = i + 1;
                            g_Battle.selection                            = 0;
                            g_Battle.cursor.panel_entry                   = 0;
                            return;
                        }
                    }
                    g_Battle.selection          = 8;
                    g_Battle.cursor.panel_entry = i + 1;
                }
                g_Battle.panel_slot = i + 1;
            }
        }
        return;
    }
    if (g_Battle.panel_slot != 0) {
        g_Battle.panel_slot = 0;
    }
}

/* func_801D22AC */
MATCH void Battle_UpdateCommandPanel(void) {
    g_BattleCommandPanelSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D22E8 */
MATCH void Battle_ShrinkCommandPanel(void) {
    u8 width;

    width = g_Battle.panel_widths[g_Battle.panel_slot];
    if (width != 0) {
        g_Battle.panel_widths[g_Battle.panel_slot] = width - 2;
    } else {
        g_Battle.phase.sub_step += 1;
    }
    Battle_DrawCommandLabel(g_Battle.panel_slot);
    Battle_DrawPartyPanel(g_UIPanelTasks[1].pos.vx, g_UIPanelTasks[1].pos.vy);
    Battle_DrawPanels(g_UIPanelTasks[2].pos.vx, g_UIPanelTasks[2].pos.vy);
}

/* The entrance row table. Each row holds the sprite pair's byte offsets. */

/* primes the battle entrance row state, then steps each of the seven
 * entrance rows through its handler and its entrance sprite pair.
 */
/* func_801D238C */
MATCH void Battle_DrawEntrances(void) {
    u8 panel_index;

    if ((g_PadStates[0].held & PADselect) == 0) {
        g_UIPanelTasks[2].state = 1;
        g_UIPanelTasks[1].state = 1;
        g_UIPanelTasks[3].state = 1;
        g_Battle.phase.sub_step++;
    }
    Battle_DrawPartyPanel(g_UIPanelTasks[1].pos.vx, g_UIPanelTasks[1].pos.vy);
    Battle_DrawDimOverlay();
    for (panel_index = 0; panel_index < 7; panel_index++) {
        Battle_DrawCommandLabel(panel_index);
        UI_IconDrawCell(panel_index, s_BattlePanelOffsets[panel_index].x + 136,
                        s_BattlePanelOffsets[panel_index].y + 88, BATTLE_PANEL_SIZE, BATTLE_PANEL_SIZE,
                        GFX_COLOR_NEUTRAL);
    }
}

/* func_801D2480 */
MATCH void Battle_GrowCommandPanel(void) {
    u8 width;

    width = g_Battle.panel_widths[g_Battle.panel_slot];
    if (width < 8u) {
        g_Battle.panel_widths[g_Battle.panel_slot] = width + 4;
    } else {
        g_Battle.phase.step     = 2;
        g_Battle.phase.sub_step = 0;
    }
}

/* func_801D24D4 */
MATCH void Battle_RunCommand(void) {
    Battle_UpdateBlink();
    g_BattleRunCommandSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D251C */
MATCH void Battle_StartDefend(void) {
    /* Direct increment changes lui a0 to lui v1 at +0x50. */
    u8* count = &g_Battle.command_count;

    g_BattleActorTurn->command.type   = BATTLE_COMMAND_DEFEND;
    g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
    g_BattleActorTurn->damage_flags.value |= BATTLER_DAMAGE_DEFENDING;
    g_BattleMessageSlot->header.mode = 2;
    g_Battle.phase.step              = 1;
    g_Battle.phase.sub_step          = 0;
    g_Battle.ui_step                 = 0;
    (*count)++;
}

/* counts every queued attacker's item action, marks each battler
 * the overlay still holds, gates the selection flag and starts the overlay's
 * stream slot.
 */
/* func_801D25A0 */
MATCH void Battle_ArmCommands(void) {
    s32  i;
    u8   rank;
    u16* flags;

    g_BattleMessageState = 2;
    i                    = 0;
    if ((s8)g_Battle.command_count > 0) {
        do {
            rank = g_Battle.command_order[i & BYTE_MASK];
            if ((rank != GAME_NONE) && ((Battle_SlotIsBlocked(rank) & BYTE_MASK) == 0)) {
                if (g_Game.members[rank].u.turn.command.type == BATTLE_COMMAND_ITEM) {
                    Battle_RestoreItem(g_Game.members[rank].u.turn.choice, g_Game.members[rank].u.turn.command.id);
                }
            }
            i += 1;
        } while ((i & BYTE_MASK) < (s8)g_Battle.command_count);
    }
    i = 0;
    if (g_Battle.party_count != 0) {
        do {
            if (((Battle_SlotIsBlocked(i & BYTE_MASK) & BYTE_MASK) == 0) &&
                ((g_Battle.action_lock == 0) || ((g_Game.members[i & BYTE_MASK].u.turn.action_flags.value &
                                                  BATTLER_ACTION_SUPPRESSION_EXEMPT) != 0))) {
                g_Game.members[i & BYTE_MASK].header.mode = 2;
            }
            i += 1;
        } while ((u32)(i & BYTE_MASK) < g_Battle.party_count);
    }
    BATTLE_RAISE_STATE(BATTLE_STATE_COMMAND_ARMED);
    EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    g_Battle.phase.step     = 0;
    g_Battle.phase.sub_step = 0;
}

/* Merged from battle_turns.c */
/* The turn setup: the turn order, the messages of a turn and the commit of a command. */

/* func_801D2740 */
MATCH void Battle_UpdateTurnSetup(void) {
    g_BattleTurnSetupStepHandlers[g_Battle.phase.step]();
}

/* func_801D277C */
MATCH void Battle_TurnSetupBegin(void) {
    u32  index;
    u8   slot;
    u16  rank;
    u32  flags;
    u16* half_flags;

    Battle_BuildTurnOrder();
    index = 0;
    if ((g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) == 0) {
        g_BattleMessageState = 2;
    }
    g_UIPanelTasks[3].state      = 2;
    g_UIPanelTasks[2].state      = 2;
    g_BattleEventSlots[0].active = 0;
    for (; (index & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        slot = index;
        if ((Battle_SlotIsBlocked(slot) & BYTE_MASK) != 0) {
            continue;
        }
        if (g_Game.members[slot].u.turn.command.type != BATTLE_COMMAND_ITEM) {
            continue;
        }
        rank = g_Game.members[slot].u.turn.command.id;
        if ((rank >> 8) == 0) {
            continue;
        }
        flags = g_Game.members[slot].u.turn.damage_flags.value;
        if (!(flags & BATTLER_DAMAGE_UNK_14)) {
            Battle_RestoreItem(g_Game.members[slot].u.turn.choice, rank);
        } else {
            g_Game.members[slot].u.turn.damage_flags.value = flags & ~BATTLER_DAMAGE_UNK_14;
        }
    }
    half_flags = &g_Battle.flags;
    *half_flags |= 8;
    Battle_RunEnemyEvents();
    if ((*half_flags & BATTLE_STATE_COMMAND_ARMED) == 0) {
        EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    }
    g_Battle.phase.step += 1;
}

/* func_801D28E8 */
MATCH void Battle_TurnSetupEnemyMessages(void) {
    u8 i;

    if (g_BattleMessageActive == 0) {
        if (g_BattleEnemyMessageCount != 0) {
            for (i = 0; i < 32; i++) {
                g_TextVariables[0][i] = 0;
            }
            for (i = 0; i < ENEMY_NAME_LENGTH; i++) {
                g_TextVariables[0][i] =
                    g_BattleEnemyBattlers[g_BattleEnemyMessages[g_BattleEnemyMessageCount - 1].owner_index].name[i];
            }
            Battle_AddMessage(1, 0, UI_MessageGetText(g_BattleEnemyMessages[g_BattleEnemyMessageCount - 1].panel_id));
            g_BattleEnemyMessageCount -= 1;
        } else {
            u8* step;

            step = &g_Battle.phase.step;
            *step += 1;
        }
    }
}

/* func_801D2A24 */
MATCH void Battle_TurnSetupWait(void) {
    u16 count;

    if (EMI_IsReady() != 0) {
        if ((g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) == 0) {
            count                 = g_Battle.step_counter;
            g_Battle.step_counter = count - 1;
            if (count != 0) {
                return;
            }
        }
        g_Battle.step_counter = 0;
        g_Battle.phase.step   = 0;
        g_Battle.phase.mode += 1;
    }
}

/* func_801D2AA8 */
MATCH void Battle_UpdateTurns(void) {
    g_BattleTurnsStepHandlers[g_Battle.phase.step]();
    if ((g_PadStates[0].held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.flags &= ~BATTLE_STATE_COMMAND_ARMED;
    }
}

/* func_801D2B1C */
MATCH void Battle_RunTurnNext(void) {
    g_BattleTurnNextSubStepHandlers[g_Battle.phase.sub_step]();
}

/* Advances the battle actor: takes the next actor from the turn table, writes the panel rows of
 * the actor and of its target, and copies the actor's stats into the damage-calculation pair.
 */
/* func_801D2B58 */
MATCH void Battle_TurnNextPick(void) {
    PartyMember*  actor;
    BattleAction* action;
    u8            id;
    u8            target;
    s32           index;
    s32           enemy;
    s32           target_enemy;
    s8            dx;
    s8            dy;

    while (g_Battle.turn_cursor < g_Battle.turn_count) {
        Seam_BreakIfOutOfBounds(g_Battle.turn_cursor, BATTLE_TURN_SLOT_COUNT);
        if (g_Battle.turn_order[g_Battle.turn_cursor] == 0xFF) {
            g_Battle.turn_cursor++;
            continue;
        }
        id = g_Battle.turn_order[g_Battle.turn_cursor];
        Seam_OnOutOfBounds(id, COMBATANT_COUNT, {
            g_Battle.turn_cursor++;
            continue;
        });

        if (id < 3) {
            Battle_CommitCommand(id);
        } else {
            Battle_ChooseEnemyAction(id - 3);
        }
        g_Battle.active_battler = id;

        if (id < 3) {
            /* FAKE: keeps the g_Game.members[0].u.turn.command.target base hoisted in s4 ahead of g_Game.members[0] in s5. */
            action                = (BattleAction*)&g_Game.members[id].u.turn.command.target;
            g_Battle.active_actor = &g_Game.members[id];
            /* FAKE: prevents sched1 from hoisting the aliased g_BattleActiveActor load above the g_Battle.active_actor store. */
            FAKE_BARRIER();
            actor                        = g_BattleActiveActor;
            g_Battle.action              = (BattleAction*)&g_Game.members[id].u.turn.command.target;
            dx = g_BattlePanelOffsets[Seam_IndexOrFallback(g_Game.members[id].chr.character_id, COMBATANT_COUNT, 0)]
                                     [Seam_IndexOrFallback(actor->facing, BATTLE_SCROLL_DIR_COUNT, 0)]
                                         .x;
            g_Battle.active_screen_x     = actor->screen_x.value + dx;
            index                        = actor->facing * 2 + g_Game.members[id].chr.character_id * 8;
            dy = g_BattlePanelOffsetsY[Seam_IndexOrFallback((u16)index, ARRAY_COUNT(g_BattlePanelOffsetsY), 0)];
            g_Battle.active_screen_y     = actor->screen_y.value + dy;
            g_Battle.active_screen_depth = actor->depth;
            g_BattleCalcStats[1]         = g_Game.members[id].chr.stats;
        } else {
            g_Battle.action              = (BattleAction*)&ENEMY_COMBATANT(id).turn.command.target;
            g_Battle.active_actor        = (PartyMember*)&ENEMY_COMBATANT(id);
            enemy                        = id - 3;
            actor                        = g_BattleActiveActor;
            g_Battle.active_screen_x     = actor->screen_x.value + g_BattleEnemyBattlers[enemy].panel_offset_x;
            dy                           = g_BattleEnemyBattlers[enemy].panel_offset_y;
            g_Battle.active_screen_y     = actor->screen_y.value + dy;
            g_Battle.active_screen_depth = actor->depth;
            g_BattleCalcStats[1]         = g_BattleEnemyBattlers[enemy].stats;
        }

        target = g_Battle.target_selector;
        if (target < 3) {
            g_Battle.selected_actor = &g_Game.members[target];
            /* FAKE: prevents sched1 from hoisting the aliased g_BattleSelectedActor load above the g_Battle.selected_actor store. */
            FAKE_BARRIER();
            actor                    = g_BattleSelectedActor;
            g_Battle.active_turn     = (BattleTurn*)&g_Game.members[target].u.turn.command.target;
            dx = g_BattlePanelOffsets[Seam_IndexOrFallback(g_Game.members[target].chr.character_id, COMBATANT_COUNT, 0)]
                                     [Seam_IndexOrFallback(actor->facing, BATTLE_SCROLL_DIR_COUNT, 0)]
                                         .x;
            g_Battle.target_screen_x = actor->screen_x.value + dx;
            index                    = actor->facing * 2 + g_Game.members[target].chr.character_id * 8;
            dy = g_BattlePanelOffsetsY[Seam_IndexOrFallback((u16)index, ARRAY_COUNT(g_BattlePanelOffsetsY), 0)];
            g_Battle.target_screen_y = actor->screen_y.value + dy;
            g_Battle.target_screen_depth = actor->depth;
        } else
#ifdef AVOID_UB
            /* Retail indexes g_BattleEnemyBattlers[target - 3] even when target_selector carries a non-single-target flag (e.g. 0x40). */
            if ((u32)(target - BATTLE_PARTY_CHARACTERS_COUNT) < 8U)
#endif
            {
                g_Battle.selected_actor  = (PartyMember*)&ENEMY_COMBATANT(target);
                g_Battle.active_turn     = (BattleTurn*)&ENEMY_COMBATANT(target).turn.command.target;
                target_enemy             = target - 3;
                actor                    = g_BattleSelectedActor;
                g_Battle.target_screen_x = actor->screen_x.value + g_BattleEnemyBattlers[target_enemy].panel_offset_x;
                dy                       = g_BattleEnemyBattlers[target_enemy].panel_offset_y;
                g_Battle.target_screen_y = actor->screen_y.value + dy;
                g_Battle.target_screen_depth = actor->depth;
            }
        g_Battle.phase.sub_step++;
        g_Battle.turn_cursor++;
        return;
    }
    g_Battle.phase.mode = BATTLE_MODE_ROUND_END;
    g_Battle.phase.step = 0;
}

/* func_801D2FC0 */
MATCH void Battle_TurnNextStart(void) {
    (void)HOOK_EVENT(HOOK_TURN_START, g_Battle.active_battler);
    if (BATTLE_IS_SCRIPTED()) {
        g_Battle.boss_event_hook(BOSS_EVENT_ACTION_START);
    }
    g_Battle.phase.step     = 1;
    g_Battle.phase.sub_step = g_Battle.action_type;
}

/* func_801D3014 */
MATCH void Battle_RunTurnAction(void) {
    g_BattleTurnActionSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D3050 */
MATCH void Battle_TurnActionPass(void) {
    volatile u8* battler;
    u8           i;

    Battle_ResetFocusCounter();
    if (g_Battle.phase.sub_step == 2 && !BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        for (i = 0; i < 32; i++) {
            g_TextVariables[0][i] = 0;
        }
        i       = 0;
        battler = &g_Battle.active_battler;
        do {
            s32 enemy_slot;

            enemy_slot = *battler - 3;
            Seam_BreakIfOutOfBounds(enemy_slot, BATTLE_ENEMY_SLOT_COUNT);
            g_TextVariables[0][i] = g_BattleEnemyBattlers[enemy_slot].name[i];
            i++;
        } while (i < 8);
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_TURN_VALUE));
    }
    BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 0);
}

/* func_801D3168 */
MATCH void Battle_TurnActionAttack(void) {
    Seam_ReturnIfNull(g_BattleActiveActor);
    Battle_SetSlotPending(g_Battle.active_battler);
    g_BattleActiveActor->header.mode = 4;
    BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 2);
}

/* func_801D31C0 */
MATCH void Battle_RunTurnActionEscape(void) {
    g_BattleTurnEscapeStepHandlers[g_Battle.ui_step]();
}

/* func_801D31FC */
MATCH void Battle_TurnEscapeStart(void) {
    Battle_ResetFocusCounter();
    Battle_QueueEvent(1, 0, 0, 30, s_BattleActionNames[10]);
    g_BattleMessageState = 1;
    Seam_ReturnIfNull(g_BattleActiveActor);
    Battle_SetSlotPending(g_Battle.active_battler);
    g_BattleActiveActor->header.mode = 9;
    g_Battle.ui_step += 1;
}

/* func_801D3280 */
MATCH void Battle_TurnEscapeWait(void) {
    if (g_Battle.pending_slot_flags == 0) {
        g_Battle.phase.step     = 3;
        g_Battle.phase.sub_step = 0;
        g_Battle.ui_step        = 0;
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
    }
}

/* func_801D32C8 */
MATCH void Battle_RunTurnActionAbility(void) {
    g_BattleTurnAbilityStepHandlers[g_Battle.ui_step]();
}

/* Merged from battle_ability_select.c */
/* The ability and target selection of the command phase. */

static u8 Battle_PickTarget(void);

/* resolves the selected ability action, draws its panel and either
 * starts the confirm step or queues the failure cues.
 */
/* func_801D3304 */
MATCH void Battle_SelectAbility(void) {
    u16 ap;
    u16 status;
    u16 action;

    {
        u16* battle_half;

        battle_half  = (u16*)&g_Battle.action_id;
        *battle_half = g_Battle.action->ability_id;
        if (Battle_CanUseAbilityOnTarget() & BYTE_MASK) {
            Battle_CancelTurn(g_Battle.active_battler);
            PORT(if (BATTLER_IS_PLAYER(g_Battle.active_battler))) {
                BATTLE_ACTIVE_PARTY.header.mode = 2;
                BATTLE_ACTIVE_PARTY.header.step = 0;
            }
            BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 0);
            return;
        }
        if (*battle_half != ABILITY_ACCESSION) {
            /* a plain store: the volatile one blocks the func_801501E4 delay-slot fill */
            LOBU(g_BattleMessageState) = 1;
            SYS_CopyString((u8*)&g_TextVariable14, (u8*)&g_Abilities[*battle_half], 12);
            Battle_QueueEvent(1, 1, 0, 60, (u8*)&g_TextVariable14);
        }
    }
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        ap     = BATTLE_ACTIVE_PARTY.chr.ap;
        status = BATTLE_ACTIVE_PARTY.chr.status;
    } else {
        ap     = ENEMY_COMBATANT(g_Battle.active_battler).ap;
        status = ENEMY_COMBATANT(g_Battle.active_battler).status;
    }
    if ((status & STATUS_SILENCED) != 0 &&
        (g_AbilityTraits[LOHU(g_Battle.action_id)].mask & (ABILITY_SILENCEABLE << 8))) {
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_CANT_USE_MAGIC));
        g_Battle.phase.step     = 0;
        g_Battle.phase.sub_step = 0;
        return;
    }
    action = g_Battle.action_id;
    if (action != ABILITY_ACCESSION) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            g_Battle.ap_cost = Char_AbilityGetCost(BATTLE_ACTIVE_PARTY.slot, action & BYTE_MASK, 1);
        } else {
            g_Battle.ap_cost =
                Char_AbilityGetCost(ENEMY_COMBATANT(g_Battle.active_battler).slot, action & BYTE_MASK, 1);
        }
    } else {
        g_Battle.ap_cost = g_BattleGeneAPCost[0];
    }
    if (ap < g_Battle.ap_cost) {
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_NOT_ENOUGH_AP));
        g_Battle.phase.step     = 0;
        g_Battle.phase.sub_step = 0;
        return;
    }
    g_Battle.selection = 0;
    if (!(Battle_PickLearner() & BYTE_MASK)) {
        g_Battle.flags |= BATTLE_STATE_UNK_5;
    }
    g_Battle.ui_step += 1;
}

/* Non-volatile view of the battle mode word (0x801463C0): ram.h declares it
 * volatile, and a volatile 16-bit load cannot be narrowed to the byte the
 * slot-selection call takes. */

/* starts a battle: clears the 0x20 setup flag, records the battle
 * mode, resolves the battler record of the random type (party records for types
 * 0-2, enemy records for 3+) and copies its position words into the 0x80146386
 * pair.
 */
/* func_801D3624 */
MATCH void Battle_TurnAbilityLoad(void) {
    u16* setup_flags;
    /* FAKE: allocator tie, record pointer in a1. */
    FAKE_REG(PartyMember*, work, "a1");
    u32 enemy_offset;
    u8  type_index;
    u16 mode;
    s32 type;

    setup_flags = &g_Battle.flags;
    if ((*setup_flags & BATTLE_STATE_UNK_5) == 0) {
        return;
    }

    *setup_flags &= ~BATTLE_STATE_UNK_5;
    Seam_ReturnIfNull(g_BattleActiveActor);
    g_BattleActiveActor->header.mode = 7;
    g_BattleActiveActor->header.step = 0;
    Battle_SetSlotPending(g_Battle.active_battler);
    mode                 = g_Battle.action_id;
    g_Battle.last_action = mode;
    if ((u16)(mode - ABILITY_RECALL) < 2 || mode == ABILITY_TRUMP) {
        type = Battle_PickTarget();
        HOOK_UPDATE(HOOK_RANDOM_ABILITY_TARGET, type, g_Battle.active_battler, g_Battle.action_id);
        type_index               = type;
        g_Battle.target_selector = type;
        Seam_GuardMissingBattleTarget(type_index, GAME_NONE, g_Battle.active_battler, Battle_ClearSlotPending,
                                      Battle_CancelTurn, &g_BattleActiveActor->header.mode,
                                      BATTLER_IS_PLAYER(g_Battle.active_battler), &g_BattleActiveActor->header.step,
                                      &g_Battle.phase.mode, BATTLE_MODE_TURNS, &g_Battle.phase.step,
                                      &g_Battle.phase.sub_step, &g_Battle.ui_step);
        Seam_GuardBattleEffectTarget(type_index, COMBATANT_COUNT, LOBU(g_Battle.action_id), Battle_LoadSelectionEffect,
                                     &g_Battle.ui_step);
        if (type_index < BATTLE_PARTY_CHARACTERS_COUNT) {
            work                    = &g_Game.members[type_index];
            g_Battle.selected_actor = work;
            /* Retail builds this pointer as base + 0x118 + row * 0x140. */
            g_Battle.active_turn    = &g_Game.members[type_index].u.turn;
            g_Battle.target_screen_x =
                work->screen_x.value +
                g_BattlePanelOffsets[Seam_IndexOrFallback(g_Game.members[type_index].chr.character_id, COMBATANT_COUNT,
                                                          0)]
                                    [Seam_IndexOrFallback(work->facing, BATTLE_SCROLL_DIR_COUNT, 0)]
                                        .x;
            g_Battle.target_screen_y =
                work->screen_y.value +
                g_BattlePanelOffsets[Seam_IndexOrFallback(g_Game.members[type_index].chr.character_id, COMBATANT_COUNT,
                                                          0)]
                                    [Seam_IndexOrFallback(work->facing, BATTLE_SCROLL_DIR_COUNT, 0)]
                                        .y;
        } else {
            work                     = (PartyMember*)&ENEMY_COMBATANT(type_index);
            g_Battle.active_turn     = &ENEMY_COMBATANT(type_index).turn;
            g_Battle.selected_actor  = work;
            g_Battle.target_screen_x = work->screen_x.value + ENEMY_COMBATANT(type_index).panel_offset_x;
            g_Battle.target_screen_y = work->screen_y.value + ENEMY_COMBATANT(type_index).panel_offset_y;
        }
        g_Battle.target_screen_depth = work->depth;
    }
    Battle_LoadSelectionEffect((LOBU(g_Battle.action_id)));
    g_Battle.ui_step += 1;
}

/* func_801D3844 */
MATCH static u8 Battle_PickTarget(void) {
    u16* state;
    u8   type;
    u8   targeting_flags;
    u16  selected_type;

    state = (u16*)&g_Battle.action_id;

    if (*state == ABILITY_RECALL) {
        type = g_BattleRecallAbilities[RANDOM_MASK(0x1Fu)];
    } else {
        type = 0u;
    }

    if ((*state == ABILITY_MAGIC_SHUFFLE) || (*state == ABILITY_TRUMP)) {
        type = g_BattleMagicShuffleAbilities[RANDOM_MASK(0x1Fu)];
    }

    targeting_flags             = g_Abilities[type].targeting_flags;
    selected_type               = type;
    g_Battle.action_id          = selected_type;
    g_Battle.action->ability_id = selected_type;

    if (targeting_flags & ABILITY_TARGET_FLAG_ALL) {
        if (targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) {
            if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                return BATTLE_TARGET_BOTH_SIDES;
            }
        }

        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                return BATTLE_TARGET_ENEMY_SIDE;
            }
            return BATTLE_TARGET_PARTY_SIDE;
        }

        if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
            return BATTLE_TARGET_PARTY_SIDE;
        }
        return BATTLE_TARGET_ENEMY_SIDE;
    }

    if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
        return g_Battle.active_battler;
    }

    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
            return Battle_PickRandomEnemySlot();
        }
    } else if (!(targeting_flags & ABILITY_TARGET_FLAG_OPPONENT)) {
        return Battle_PickRandomEnemySlot();
    }

    return Battle_PickRandomLivingSlot();
}

/* once the overlay loader is ready, starts the selection sound from the pending slot's type byte and the
 * panel record, arms the panel state bytes and clears the scene stage counter.
 */
/* func_801D39BC */
MATCH void Battle_TurnAbilityStart(void) {
    if (EMI_IsReady() != 0) {
        Battle_StartActionEffect((u8)g_Battle.action->ability_id, g_BattleActiveActor);
        BATTLE_SET_PHASE_UI(BATTLE_MODE_TURNS, 2);
    }
}

/* func_801D3A28 */
MATCH void Battle_RunTurnActionItem(void) {
    g_BattleTurnItemStepHandlers[g_Battle.ui_step]();
}

/* arms the queued selection from the pending slot: when already resolved it seeds the active battler's work
 * record and advances the panel state, otherwise it resolves the selection resource and queues the 30-frame event.
 */
/* func_801D3A64 */
MATCH void Battle_TurnItemName(void) {
    u16 packed;

    g_Battle.action_id = g_Battle.action->ability_id;
    if ((Battle_CanUseItemOnTarget() & BYTE_MASK) != 0) {
        Battle_RestoreQueuedItem(g_Battle.active_battler);
        Battle_CancelTurn(g_Battle.active_battler);
        PORT(if (BATTLER_IS_PLAYER(g_Battle.active_battler))) {
            BATTLE_ACTIVE_PARTY.header.mode = 2;
            BATTLE_ACTIVE_PARTY.header.step = 0;
        }
        BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 0);
        return;
    }
    packed = g_Battle.action->ability_id;
    SYS_CopyString((u8*)&g_TextVariable14, Item_GetRecord(packed >> 8, packed & BYTE_MASK), 12);
    Battle_QueueEvent(1, 1, 0, 30, (u8*)&g_TextVariable14);
    g_Battle.selection   = 0;
    g_BattleMessageState = 1;
    g_Battle.ui_step += 1;
}

/* func_801D3BB4 */
MATCH void Battle_TurnItemLoad(void) {
    Seam_ReturnIfNull(g_BattleActiveActor);
    Seam_ReturnIfNull(g_Battle.action);
    g_BattleActiveActor->header.mode = 0xC;
    Battle_SetSlotPending(g_Battle.active_battler);
    Battle_LoadItemSelectionEffect(g_Battle.action->ability_id);
    g_Battle.ui_step += 1;
}

/* once the overlay loader is ready, starts the selection sound from the pending slot's 16-bit value and the
 * panel record, arms the panel state bytes and clears the scene stage counter.
 */
/* func_801D3C1C */
MATCH void Battle_TurnItemStart(void) {
    if (EMI_IsReady() != 0) {
        Battle_AllocActionEffect(g_Battle.action->ability_id, g_BattleActiveActor);
        BATTLE_SET_PHASE_UI(BATTLE_MODE_TURNS, 2);
    }
}

/* func_801D3C88 */
MATCH void Battle_RunTurnEffect(void) {
    g_BattleTurnEffectSubStepHandlers[g_Battle.phase.sub_step]();
}

/* resets the action step of every queued battler and every overlay
 * slot that is still claimed, then arms the escape timer while nothing else
 * holds the phase.
 */
/* func_801D3CC4 */
MATCH void Battle_TurnEffectPlay(void) {
    u8 i;

    for (i = 0; (i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT; i += 1) {
        if (((g_Game.members[i].u.turn.damage_flags.value & BATTLER_DAMAGE_TAKEN) != 0) &&
            (g_Game.members[i].header.mode != 6)) {
            g_Game.members[i].header.mode  = 6;
            g_Game.members[i].header.step  = 0;
            g_Game.members[i].sub.sub_step = 0;
            g_Game.members[i].pick.vars    = 0;
            Battle_SetSlotPending(i);
        }
    }
    for (i = 3; (i & BYTE_MASK) < COMBATANT_COUNT; i += 1) {
        if (((ENEMY_COMBATANT(i).turn.damage_flags.value & BATTLER_DAMAGE_TAKEN) != 0) &&
            (ENEMY_COMBATANT(i).header.mode != 6)) {
            ENEMY_COMBATANT(i).header.mode = 6;
            ENEMY_COMBATANT(i).header.step = 0;
            ENEMY_COMBATANT(i).sub_step    = 0;
            ENEMY_COMBATANT(i).pick        = 0;
            Battle_SetSlotPending(i);
        }
    }
    if (((Battle_AnyDamagePending() & BYTE_MASK) == 0) && (g_Battle.pending_slot_flags == 0) &&
        ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) != 0)) {
        g_Battle.phase.sub_step += 1;
    }
}

/* func_801D3E80 */
MATCH void Battle_TurnEffectKeyOff(void) {
    s32 voice;
    u16 selection;
    u32 entry_index;
    u8* counter;

    for (voice = 16; (voice & BYTE_MASK) < 24u; voice++) {
        SsUtKeyOffV(voice & BYTE_MASK);
    }

    if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) {
        entry_index = g_BattleActionSelection[g_Battle.action_id];
        /* mode 4 shares the stream-entry test below */
        goto check_entry;
    }
    if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ITEM) {
        selection   = g_Battle.action->ability_id;
        entry_index = g_BattleItemSelectionRows[selection >> 8][selection & BYTE_MASK];
    check_entry:
        if (g_BattleSelections[entry_index].id != 0xFFFFu) {
            EMI_ArchiveLoad(EMI_SLOT_BATL_RET);
        }
    }
    counter = &g_Battle.phase.sub_step;
    *counter += 1u;
}
