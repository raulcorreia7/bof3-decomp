/* area011: one source file; the bytes show no boundary inside this image. */
#include "area011_13.h"

/* func_801F2C04 */
MATCH static s32 Area_StepCameraDistance(void) {
    if (g_AreaCameraOffsetZ >= -0x13FF) {
        g_AreaCameraOffsetZ = g_AreaCameraOffsetZ - 0xA0;
    }
    g_AreaCameraRefreshCount = 2;
}

MATCH void func_801F2C44(void) {
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    SELF_SET(g_Game.members);
    index     = g_PartyFieldOrder[2];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = D_801F2D78[index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != GAME_NONE) {
        SELF(Actor)->param.unk_0B = result;
    }
}

MATCH void func_801F2CC4(void) {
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
            p[1] = 0x21080000;
            p[0] = 0x21080000;
            return;
        }
        p = (u32*)((u8*)p + ((v >> 14) & 0x3FC));
    }
}
