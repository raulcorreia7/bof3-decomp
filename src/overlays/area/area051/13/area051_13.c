/* area051: one source file; the bytes show no boundary inside this image. */
#include "area051_13.h"

MATCH s32 func_801F2C04(void) {
    u8 code;

    code = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->voice_flags.raw);
    if (code != 0xFF && !(g_Game.walk_flags & AREA_WALK_TRANSITION) && g_GameStateIndex == GAME_REQUEST_IDLE) {
        Actor_StartMemberFloorDamage(code, 1);
    }
}

MATCH void func_801F2C7C(void) {
    Actor* source;
    s32    y;

    source = g_CurrentActor;
    source -= 10;
    SELF(Actor)->pos.x.fixed      = source->pos.x.fixed;
    y                             = source->pos.y.fixed;
    SELF(Actor)->pos.y.fixed      = y;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, y) - 0x40;
}

/* func_801F2CD8 */
MATCH static void UI_MessageAnswerSelect(void) {
    WORLD_SELECT_ANSWER_MESSAGE(1, 0x14);
}

MATCH static void func_801F2D00(void) {
    u32* p;

    if (SYS_TestFlag(g_SceneFlagRows[SCENARIO_DESERT_OF_DEATH], 19) == 0) {
        return;
    }
    if (SYS_TestFlag(g_SceneFlagRows[SCENARIO_DESERT_OF_DEATH], 20) != 0) {
        return;
    }
    p = (u32*)(MAP_BUNDLE_BASE + (AREA_MAP_BUNDLE->record_list_offset << 2));
    if (*p == 0) {
        return;
    }
    while (*p != 0) {
        u32 v = *p;
        if ((v & AREA_RECORD_TYPE_MASK) == AREA_RECORD_TYPE_81) {
            p += 2;
            p[1] = AREA051_RECORD_81_WORD;
            p[0] = AREA051_RECORD_81_WORD;
            return;
        }
        p = (u32*)((u8*)p + ((v >> 14) & 0x3FC));
    }
}
