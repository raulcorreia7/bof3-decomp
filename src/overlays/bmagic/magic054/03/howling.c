/* magic054: one source file; the bytes show no boundary inside this image. */
#include "magic054_03.h"

/* func_801EEC2C */
MATCH static void BMagic_HowlingTask(void) {
    BMagicHowlingStepHandlers table;

    table = g_BMagicHowlingStepHandlers;
    SYS_DISPATCH_TASK(table.steps, mode, g_Self);
}

/* Spawns one effect slot per living battler on the selected side, marks each slot busy, and otherwise applies the encounter 0x37 damage flags and advances the local work. */
/* func_801EEC98 */
MATCH static void BMagic_HowlingStart(void) {
    PartyMember* member;
    PartyMember* saved;
    u32          index;
    u8           i;

    if (g_Battle.encounter == BATTLE_ENC_MYRIA) {
        func_800A9610(g_Battle.target_selector, 0x10);
        SELF(PartyMember)->header.mode = 3;
        SELF(PartyMember)->arg.count   = 0x1E;
        return;
    }
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            BattleWorkImage* image;
            BattleWorkImage* slot;
            PartyMember*     work;

            if (func_801DB524((u8)(i + 3)) != 0) {
                continue;
            }
            Battle_RequestScriptAsEnemyActor((u8)(i + 3), 4);
            index                                      = func_801E590C(1, 0x2C);
            image                                      = (BattleWorkImage*)&g_BattleEnemyBattlers[i];
            slot                                       = (BattleWorkImage*)&D_801EC330[index & BYTE_MASK];
            *slot                                      = *image;
            work                                       = SELF(PartyMember);
            D_801EC330[index & BYTE_MASK].slot_mode    = 1;
            D_801EC330[index & BYTE_MASK].header.mode  = 0;
            D_801EC330[index & BYTE_MASK].header.step  = 0;
            D_801EC330[index & BYTE_MASK].effect_type  = 0x2C;
            D_801EC330[index & BYTE_MASK].param.timer  = i;
            D_801EC330[index & BYTE_MASK].target.party = work;
            SELF(PartyMember)->param.timer++;
            g_BattleEnemyBattlers[i].header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
        }
    } else {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            BattleWorkImage* image;
            BattleWorkImage* slot;
            PartyMember*     work;

            if (func_801DB524(i) != 0) {
                continue;
            }
            member = &g_Game.members[i];
            saved  = SELF(PartyMember);
            SELF_SET(member);
            Script_Select((u8)(member->facing + 0x10));
            SELF_SET(saved);

            index                                      = func_801E590C(1, 0x2C);
            image                                      = (BattleWorkImage*)member;
            slot                                       = (BattleWorkImage*)&D_801EC330[index & BYTE_MASK];
            *slot                                      = *image;
            work                                       = SELF(PartyMember);
            D_801EC330[index & BYTE_MASK].slot_mode    = 1;
            D_801EC330[index & BYTE_MASK].header.mode  = 0;
            D_801EC330[index & BYTE_MASK].header.step  = 0;
            D_801EC330[index & BYTE_MASK].effect_type  = 0x2C;
            D_801EC330[index & BYTE_MASK].param.timer  = i;
            D_801EC330[index & BYTE_MASK].target.party = work;
            SELF(PartyMember)->param.timer++;
            g_Game.members[i].header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
        }
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Hit.inc.c"

#include "shared/Effect_StartPlaying.inc.c"

#include "overlays/bmagic/shared/Effect_WaitThenDamage.inc.c"

/* func_801EF158 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF19C */
MATCH static void BMagic_HowlingChildUpdate(void) {
    BMagicHowlingChildStepHandlers handlers;

    handlers = g_BMagicHowlingChildStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
}

/* func_801EF238 */
MATCH static void BMagic_HowlingChildStart(void) {
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEnemyBattlers[SELF(PartyMember)->param.timer].pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEnemyBattlers[SELF(PartyMember)->param.timer].pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEnemyBattlers[SELF(PartyMember)->param.timer].pos.z.fixed;
    } else {
        SELF(PartyMember)->pos.x.fixed = g_Game.members[SELF(PartyMember)->param.timer].pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_Game.members[SELF(PartyMember)->param.timer].pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_Game.members[SELF(PartyMember)->param.timer].pos.z.fixed;
    }
    SELF(PartyMember)->scale.x    = COORD_ONE;
    SELF(PartyMember)->scale.y    = COORD_ONE;
    SELF(PartyMember)->scale_flag = 2;
    SELF(PartyMember)->vars[0]    = -0xC60;
    SELF(PartyMember)->vars[1]    = 0x1080;
    SELF(PartyMember)->vars[3]    = 0x60;
    SELF(PartyMember)->vars[4]    = -0x80;
    SELF(PartyMember)->header.step++;
}

/* func_801EF3A4 */
MATCH static void BMagic_HowlingChildOut(void) {
    Script_AnimStepLoop();
    SELF(PartyMember)->vars[0] += SELF(PartyMember)->vars[3];
    SELF(PartyMember)->vars[1] += SELF(PartyMember)->vars[4];
    SELF(PartyMember)->scale.x += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->scale.y += SELF(PartyMember)->vars[1];
    if (SELF(PartyMember)->vars[0] == 0) {
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF43C */
MATCH static void BMagic_HowlingChildHold(void) {
    u8 timer;

    Script_AnimStepLoop();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->vars[3] = 0x60;
        SELF(PartyMember)->vars[4] = -0x80;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF4A8 */
MATCH static void BMagic_HowlingChildBack(void) {
    PartyMember* member;

    Script_AnimStepLoop();
    member = SELF(PartyMember);
    member->vars[0] += member->vars[3];
    member->vars[1] += member->vars[4];
    member->scale.x += member->vars[0];
    member->scale.y += member->vars[1];
    if (member->vars[0] == 0xC00) {
        member->header.step++;
    }
}

/* func_801EF534 */
MATCH static void BMagic_HowlingChildEnd(void) {
    u8 value;
    u8 value2;

    if (Script_AnimStepOnce() & BYTE_MASK) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            value2                                     = SELF(PartyMember)->param.timer;
            g_BattleEnemyBattlers[value2].header.flags = g_BattleEnemyBattlers[value2].header.flags & 0xBF;
        } else {
            value                              = SELF(PartyMember)->param.timer;
            g_Game.members[value].header.flags = g_Game.members[value].header.flags & ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        }
        SELF(PartyMember)->header.step += 1;
    }
}

#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"
