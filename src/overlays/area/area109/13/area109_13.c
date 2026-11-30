/* area109: one source file; the bytes show no boundary inside this image. */
#include "area109_13.h"

static s32 func_801F2D04(void);

/* area109's code in link order: one translation unit for the whole .text run. */

MATCH void func_801F2C04(void) {
    u8  step;
    u16 height;
    s32 shade;
    s32 row;
    s32 col;

    step = SELF(Actor)->header.step;
    if (step != func_801F2D04()) {
        SELF(Actor)->header.step      = func_801F2D04();
        height                        = g_AreaVariantHeights[SELF(Actor)->header.step];
        COORD_INT(SELF(Actor)->pos.z) = height;
        shade                         = ((s16)height != -0x80) << 4;
        for (row = 3; row < 7; row++) {
            for (col = 0x42; col < 0x45; col++) {
                *(g_AreaCellCodes + row * AREA_MAP_BUNDLE->width + col) = shade;
            }
        }
    }
    g_AreaSceneMode = g_AreaVariantModes[SELF(Actor)->header.step];
}

MATCH static s32 func_801F2D04(void) {
    s32 i;
    s32 flags;

    flags = 0;
    i     = 0;
    do {
        if (SYS_TestFlag(g_SceneEventFlags, D_801F2E90[i]) != 0) {
            flags |= 1 << i;
        }
        i++;
    } while (i < 3);
    return flags + 1;
}

MATCH s32 func_801F2D78(s32 arg0, s32 arg1) {
    s32 roll;
    u8* flag_id;

    if ((arg0 & 0xFF) != 0x1C) {
        return 0;
    }
    if ((arg1 & 0xFF) != 6) {
        return 0;
    }
    if (g_Game.members[0].facing != FACING_RIGHT) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, 0x1C) != 0) {
        return 0;
    }
    flag_id = D_801F2E90;
    roll    = func_801F2D04() % 6;
    do {
        SYS_ClearFlag(g_SceneEventFlags, *flag_id);
        if (roll & 1) {
            SYS_SetFlag(g_SceneEventFlags, *flag_id);
        }
        flag_id += 1;
        roll >>= 1;
    } while ((s32)flag_id < (s32)(D_801F2E90 + 3));
    Scene_StartToggleLock(0xF);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
    return 1;
}
