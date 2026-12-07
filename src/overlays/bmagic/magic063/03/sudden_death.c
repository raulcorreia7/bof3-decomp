/* magic063: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic063_03.h"

static void BMagic_SuddenDeathSpawn(void);
static void BMagic_DispatchEffectModeAt1(void);

/* func_801EEC18 */
MATCH static void BMagic_SuddenDeathTask(void) {
    PartyMember* saved;
    PartyMember* swap;
    s32          count;

    BMagic_DispatchTaskPair(BMagic_SuddenDeathSpawn, Effect_StartOnZeroTick);
    count = 0;
    do {
        if (D_801F0454[(u8)count << 5] & 0x1) {
            saved                 = g_BattleEffectBattler;
            swap                  = BMagic_ClaimTask((u8)count << 5);
            g_BMagicOrbit         = D_801F0454 + ((u8)count << 5);
            g_BattleEffectBattler = swap;
            BMagic_DispatchEffectModeAt1();
            g_BattleEffectBattler = saved;
        }
        count += 1;
    } while ((u8)count < 96);
}

/* func_801EECF8 */
MATCH static void BMagic_SuddenDeathSpawn(void) {
    u8 slot;
    u8 i;
    u8 battler;

    for (i = 0; i < 0x60; i++) {
        D_801F0454[i << 5]       = 0;
        D_801F0454[(i << 5) + 1] = 0;
        D_801F0454[(i << 5) + 2] = 0;
    }
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 8; i++) {
        battler = i + BATTLE_PARTY_CHARACTERS_COUNT;
        if (!Battle_SlotIsBlocked(battler) && g_Battle.active_battler != i + BATTLE_PARTY_CHARACTERS_COUNT) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 104);
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].pick.vars    = battler;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        battler = i;
        if (!Battle_SlotIsBlocked(battler) && g_Battle.active_battler != battler) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 104);
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].pick.vars    = i;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEF30 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

MATCH void func_801EEF74(void) {
    BMagicSuddenDeathStepHandlers handlers;

    handlers = D_801EEC04;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

MATCH static void func_801EEFE4(void) {
    PartyMember* record;
    PartyMember* target;
    PartyMember* claims;
    PartyMember* count;
    u8           index;
    u8           claimed;
    s32          offset;
    u32          random;

    index = SELF(PartyMember)->pick.vars;
    if (index < BATTLE_PARTY_CHARACTERS_COUNT) {
        record = &g_Game.members[index];
    } else {
        record = (PartyMember*)&g_BattleEnemies[index * BATTLE_ENEMY_STRIDE];
    }
    target                         = SELF(PartyMember);
    target->pos.x.fixed            = record->pos.x.fixed;
    target->pos.y.fixed            = record->pos.y.fixed;
    target->pos.z.fixed            = record->pos.z.fixed + TO_COORD(512);
    random                         = RANDOM_MASK(0xF);
    SELF(PartyMember)->arg.count   = random + 1;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.step += 1;
    claimed = BMagic_SuddenDeathMoteAlloc();
    if (claimed != GAME_NONE) {
        offset                                  = claimed << 5;
        claims                                  = SELF(PartyMember);
        D_801F0454[offset + 1]                  = 1;
        count                                   = SELF(PartyMember);
        FIELD(PartyMember*, D_801F0470, offset) = claims;
        count->param.timer++;
    }
}

MATCH static void func_801EF110(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        if (g_BattleEffectBattler->param.timer == 1) {
            SELF(PartyMember)->header.step = 3;
        } else {
            g_BattleEffectBattler->param.timer -= 1;
            SELF(PartyMember)->header.step += 1;
        }
    }
}

MATCH void func_801EF190(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Effect_Reset();
    }
}

MATCH static void func_801EF1C8(void) {
    u8           i;
    u8           slot;
    u8           val;
    s32          off;
    PartyMember* task;

    if (SELF(PartyMember)->param.timer != 0) {
        return;
    }
    i = 0;
    do {
        slot = BMagic_SuddenDeathMoteAlloc();
        if (slot != GAME_NONE) {
            off                                  = slot << 5;
            task                                 = SELF(PartyMember);
            D_801F0454[off + 1]                  = 0;
            D_801F0454[off + 4]                  = i;
            FIELD(PartyMember*, D_801F0470, off) = task;
            val                                  = ((i >> 1) & 0x70) + (RANDOM_MASK(0xF)) + 1;
            D_801F0454[off + 10]                 = val;
            D_801F0454[off + 8]                  = 0x40 - val;
            SELF(PartyMember)->param.timer++;
        }
        i++;
    } while (i < 0x5C);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
    SELF(PartyMember)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_EndOnZeroTick.inc.c"

/* func_801EF340 */
MATCH static void BMagic_DispatchEffectModeAt1(void) {
    SYS_DISPATCH_TASK(g_BMagicEffectModeHandlers + 1, mode, g_BMagicOrbit);
}

MATCH static void func_801EF384(void) {
    SYS_DISPATCH_BYTE(D_801F040C, g_BMagicOrbit->header.step);
    if (g_BMagicOrbit->header.flags != 0 && g_BMagicOrbit->header.step != 0) {
        Effect_SetOrbitModelMatrix();
        BMagic_SuddenDeathMoteDraw();
        PopMatrix();
    }
}

/* func_801EF40C */
