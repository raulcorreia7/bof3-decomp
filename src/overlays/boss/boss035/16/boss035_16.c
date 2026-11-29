/* boss035: one source file; the bytes show no boundary inside this image. */
#include "boss035_16.h"

MATCH void func_800C181C(void) {
    SYS_DISPATCH_TASK(D_800C1D2C, 1, g_Self);
}

MATCH void func_800C1860(void) {
    Boss_StartEnemyScriptAction(D_800C1D04, func_800C18C4, D_800C1D1C);
}

MATCH void func_800C18C4(s32 mode) {
    D_800C1D5C[(u8)mode]();
}

MATCH void func_800C18FC(void) {
}

/* func_800C1904 */
MATCH void Boss_DoNothing(void) {
}

MATCH void func_800C190C(void) {
    u16* flags = &g_Battle.flags;

    if ((*flags & BATTLE_STATE_WINDOW_BUSY) != 0 && WINDOW_EFFECT_IDLE()) {
        g_AreaDrawFlags = 0;
        *flags &= ~BATTLE_STATE_WINDOW_BUSY;
    }
}

MATCH void func_800C1950(void) {
    SYS_DISPATCH_TASK(D_800C1D68, 1, g_Self);
}

MATCH void func_800C1994(void) {
    Boss_StartEnemyScriptAction(D_800C1D10, func_800C19F8, D_800C1D24);
}

MATCH void func_800C19F8(s32 mode) {
    D_800C1D98[(u8)mode]();
}

MATCH void func_800C1A30(void) {
    g_Battle.target_selector = 3;
}

/* func_800C1A44 */
MATCH void Boss_DoNothing_800C1A44(void) {
}

/* func_800C1A4C */
MATCH void Boss_DoNothing_800C1A4C(void) {
}

MATCH void func_800C1A54(void) {
    SYS_DISPATCH_TASK(D_800C1DA4, 1, g_Self);
}

MATCH void func_800C1A98(void) {
    Boss_StartEnemyScriptAction(D_800C1D04, func_800C1AFC, D_800C1D1C);
}

MATCH void func_800C1AFC(s32 mode) {
    D_800C1DD4[(u8)mode]();
}

/* func_800C1B34 */
MATCH void Boss_DoNothing_800C1B34(void) {
}

/* func_800C1B3C */
MATCH void Boss_DoNothing_800C1B3C(void) {
}

/* func_800C1B44 */
MATCH void Boss_DoNothing_800C1B44(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH u8 Boss_RunBattleEvent(u32 mode) {
    switch ((u8)mode) {
        case BOSS_EVENT_RESTART_BEGIN:
            if (Battle_SlotIsBlocked(3) != 0) {
                g_Battle.outcome.result |= BATTLE_RESULT_VICTORY;
            }
            break;
        case BOSS_EVENT_ACTION_START:
            break;
        case BOSS_EVENT_TURN_END:
            break;
        case BOSS_EVENT_TICK:
            break;
        case BOSS_EVENT_EFFECTS_LOADED:
            break;
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

MATCH void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.step = 21;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

#include "overlays/boss/shared/Boss_SetEndWindowBody.h"

MATCH void Boss_EndBattle(void) {
    BOSS_SET_END_WINDOW_BODY();
}

#include "overlays/boss/shared/Boss_InstallBattleHooks2.h"

MATCH u8 Boss_RunBattleEvent2(u32 mode) {
    return 0;
}

#include "overlays/boss/shared/Boss_ChooseBattleEnding2.h"

MATCH void Boss_EndBattle2(void) {
}
