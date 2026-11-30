/* The effect steps that follow the effect dispatch. */
#include "battle_15.h"

static void Battle_DamageDelayStart(void);
static void Battle_DamageDelayWait(void);

/* func_800ADE6C */
MATCH void Battle_CommandGridIconUpdate(void) {
    PartyMember* work;
    BattleSlot*  entries;
    BattleSlot*  entry;
    s32          slot;

    if ((g_UIPanelTasks[19].active & 0x1) == 0) {
        SELF(PartyMember)->header.mode = 2;
        SELF(PartyMember)->header.step = 0;
        return;
    }
    if ((s16)g_UIPanelTasks[19].u.addr.unk_1E != (s16)g_UIPanelTasks[19].u.battle.row_base) {
        SELF(PartyMember)->header.mode = 0;
        return;
    }
    work                 = SELF(PartyMember);
    work->screen_x.value = g_UIPanelTasks[19].pos.vx + (work->timer * 0x16 + 0x44);
    work->screen_y.value = g_UIPanelTasks[19].pos.vy + (work->arg.count * 0x20 + 0x22);
    entries              = D_80145518;
    entry                = &entries[(s16)g_UIPanelTasks[19].u.battle.row_base + work->arg.count];
    slot                 = (&entry->slot_00)[work->timer];
    if (slot != GAME_NONE) {
        Script_Request(slot);
        /* FAKE: opaque slot so CSE cannot fold the second test. */
        FAKE_OPAQUE(slot);
    }
    if (slot != GAME_NONE) {
        Script_AnimStepLoop();
        Area_AddActor();
    }
}

/* func_800ADF9C */
MATCH void Battle_EndEffect_800ADF9C(void) {
    Effect_Reset();
}

/* func_800ADFBC */
MATCH void Battle_RunActionEffect(void) {
    if (g_Battle.flags & BATTLE_STATE_AP_PAID) {
        D_800B65FC[SELF(PartyMember)->slot].handler();
    }
}

/* func_800AE014 */
MATCH static void Battle_UpdateDamageDelay(void) {
    Callback handlers[2] = {Battle_DamageDelayStart, Battle_DamageDelayWait};

    handlers[SELF(Actor)->header.mode]();
}

/* Stores 60 in byte 9 and increments byte 1 of the scratchpad buffer at slots[0x11]. */
/* func_800AE06C */
MATCH static void Battle_DamageDelayStart(void) {
    void** slots;
    void*  sp_ptr;

    slots            = SP_PTR(void*, 0u);
    sp_ptr           = slots[0x11];
    ((u8*)sp_ptr)[9] = 0x3C;
    sp_ptr           = slots[0x11];
    ((u8*)sp_ptr)[1]++;
}

/* Main-executable battle-selection cell consumed by the countdown arm. */

/* func_800AE09C */
MATCH static void Battle_DamageDelayWait(void) {
    u8 count;

    count = SELF(Actor)->timer;
    if (count == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    } else {
        SELF(Actor)->timer = count - 1;
    }
}

/* func_800AE108 */
MATCH void Battle_StartActionEffect(s32 battler_index, s32 work_ptr) {
    s32           linked_slot;
    s32           work_cell;
    s32           queued_slot;
    u8            action_id;
    volatile u16* active_index;

    work_cell                                   = work_ptr;
    action_id                                   = battler_index;
    active_index                                = &g_Battle.action_id;
    *active_index                               = action_id & BYTE_MASK;
    queued_slot                                 = Battle_AllocEffect(2, g_BattleActionSelection[action_id & BYTE_MASK]) & BYTE_MASK;
    g_BattleEffects[queued_slot].target.address = work_cell;
    if (D_801CA71C[*active_index].mask & 0x1000) {
        linked_slot                                = Battle_AllocEffect(1, 67U) & BYTE_MASK;
        g_BattleEffects[linked_slot].target.effect = &g_BattleEffects[queued_slot];
        g_BattleEffects[linked_slot].unk_0B        = action_id;
    }
}
