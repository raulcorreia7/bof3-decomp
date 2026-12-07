/* boss036: one source file; the bytes show no boundary inside this image. */
#include "boss036_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunPartnerScript(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunAltEvent(u32 mode);
static void Boss_ChooseAltEnding(void);
static void Boss_EndAltBattle(void);

/* func_800C1810 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1854 */
MATCH static void Boss_InitEnemyAction(void) {
    Boss_StartEnemyScriptAction(g_BossLungeScripts, Boss_EnemyScriptMode, g_BossLungeSoundIds);
}

/* func_800C18B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18FC */
MATCH void Boss_StartLungeAttack(void) {
    u8 type;

    type                        = g_BattleCurrentEnemy->type;
    SELF(PartyMember)->arg.vars = ENCOUNTER_ENEMIES[type].script_args[2];
    Battle_RequestEnemyScript(2);
    func_801E30F8();
    SELF(PartyMember)->vars[0] = 0x4000;
    SELF(PartyMember)->vars[3] = SELF(PartyMember)->pos.x.fixed + 0x30000;
    SELF(PartyMember)->header.step++;
}

/* func_800C1980 */
MATCH static void Boss_StepLungeAttack(void) {
    PartyMember* member;

    if (--SELF(PartyMember)->arg.count == 0) {
        Battle_PlayEnemySE(*g_BattleCurrentEnemy->sound_ids);
    }
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    if (SELF(PartyMember)->pos.x.fixed == SELF(PartyMember)->vars[3]) {
        Battle_MarkDamaged(g_Battle.target_selector);
        Battle_TriggerCritical();
        member = SELF(PartyMember);
        member->header.mode++;
        member->vars[3] -= 0x30000;
        SELF(PartyMember)->header.step = 0;
    }
    Battle_IsEnemyBlocked();
}

/* func_800C1A54 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunAltStep.inc.c"

/* func_800C1A98 */
MATCH static void Boss_RetreatFromLunge(void) {
    Actor* work = SELF(Actor);

    work->pos.x.fixed -= work->vel.x;
    if (work->pos.x.fixed == work->args[0]) {
        work->header.step++;
    }
    func_801E30F8();
}

MATCH static void func_800C1AE8(void) {
    u16* flags;

    func_801E30F8();
    BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
    Battle_ResetEnemyTurn();
}

/* func_800C1B24 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1B5C */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1B64 */
MATCH static void Boss_DoNothing_800C1B64(void) {
}

/* func_800C1B6C */
MATCH void Boss_SpawnCastOverlay(void) {
    u32           effect_slot;
    u8            effect_index;
    u32           effect_offset;
    s32           enemy_index;
    u8*           effect_base;
    EnemyBattler* enemy_base;
    Cpy16*        src;
    Cpy16*        dest;
    Cpy16*        end;
    u32*          record;

    record = SELF(u32);
    if ((record[0] & 0xFFFF00) == 0x10700) {
        effect_slot   = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 3);
        effect_index  = effect_slot & BYTE_MASK;
        effect_offset = effect_index * BATTLE_EFFECT_STRIDE;
        /* FAKE: retail reads the active enemy after computing the effect offset. */
        FAKE_BARRIER();
        enemy_index = g_Battle.active_battler;
        effect_base = (u8*)g_BattleEffects;
        dest        = (Cpy16*)(effect_base + effect_offset);
        enemy_base  = g_BattleEnemyBattlers;
        enemy_index -= BATTLE_PARTY_CHARACTERS_COUNT;
        src = (Cpy16*)&enemy_base[enemy_index];
        end = src + 7;
        do {
            *dest = *src;
            src += 1;
            dest += 1;
        } while (src != end);
        /* FAKE: hold tail store before tail. */
        COPY_TAIL_WORD(dest, src);
        g_BattleEffects[effect_index].header.mode = 0;
        g_BattleEffects[effect_index].header.step = 0;
        g_BattleEffects[effect_index].slot_mode   = 3;
        g_BattleEffects[effect_index].effect_type = 3;
        g_BattleEffects[effect_index].arg.count   = 0;
        g_BattleEffects[effect_index].action_step = 3;
    }
}

/* func_800C1C98 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunPartnerMode.inc.c"

/* func_800C1CDC */
MATCH static void Boss_InitPartnerAction(void) {
    Boss_StartEnemyScriptAction(g_BossLungeScripts, Boss_RunPartnerScript, g_BossLungeSoundIds);
}

/* func_800C1D40 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunPartnerScript.inc.c"

#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1DB0 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1DB8 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 8;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1E04 */
MATCH static void Boss_EndBattle(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallAltHooks.inc.c"

/* func_800C1E44 */
MATCH static u8 Boss_RunAltEvent(u32 mode) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseAltEnding.inc.c"

/* func_800C1E98 */
MATCH static void Boss_EndAltBattle(void) {
}

/* func_800C1EA0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunThirdMode.inc.c"

#include "overlays/boss/shared/Boss_UpdateSubStep.inc.c"

/* func_800C1F44 */
MATCH static void Boss_InitCastOverlay(void) {
    SELF(Actor)->param.value = 0;
    SELF(Actor)->timer       = 0;
    Script_Select(1);
    Script_AnimStepLoop();
    Area_AddActor();
    SELF(Actor)->header.step++;
}

/* func_800C1FA4 */
MATCH static void Effect_AddActor(void) {
    Script_AnimStepLoop();
    Area_AddActor();
    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        SELF(Actor)->header.step++;
    }
}

/* func_800C2000 */
MATCH static void Boss_ResetEffect(void) {
    Effect_Reset();
}

/* D_800C2020 */
u8 g_BossLungeScripts[12] = {0x00, 0x00, 0x04, 0x04, 0x03, 0x03, 0x02, 0x02, 0x00, 0x00, 0x00, 0x00};

/* D_800C202C */
u16 g_BossLungeSoundIds[4] = {0x0600, 0x0601, 0xFFFF, 0xFFFF};

/* D_800C2034 */
Callback g_BossModeHandlers[12] = {Boss_InitEnemyAction,  Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Boss_RunStep,          Boss_RunAltStep,
                                   Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing, func_801E5288};

/* D_800C2064 */
Callback g_BossStepHandlers[2]            = {Boss_StartLungeAttack, Boss_StepLungeAttack};
/* D_800C206C */
Callback g_BossAltStepHandlers[2]         = {Boss_RetreatFromLunge, func_800C1AE8};
/* D_800C2074 */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1B64, Boss_SpawnCastOverlay};

/* D_800C2080 */
Callback g_BossPartnerModeHandlers[12] = {Boss_InitPartnerAction, Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Boss_RunStep,          Boss_RunAltStep,
                                          Battle_EnemyUpdateHit,  Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing, func_801E5288};

/* D_800C20B0 */
Callback g_BossPartnerScriptHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1B64, Boss_SpawnCastOverlay};

/* D_800C20BC */
Callback g_BossThirdModeHandlers[1] = {Boss_UpdateSubStep};
