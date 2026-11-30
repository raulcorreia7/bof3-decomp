/* area186: one source file; the bytes show no boundary inside this image. */
#include "area186_13.h"

/* area186's code in link order: one translation unit for the whole .text run. */

MATCH void func_801F2C04(void) {
    u16 count;
    s8* step = &g_SceneEventState.step;

    switch (*step) {
        case 0:
            if (g_AreaCameraY == 0x4400) {
                s32* target = &g_AreaScrollTargetY;
                s32* focus  = &g_AreaFocus.y.fixed;
                s32* party  = &g_PartyPos.y.fixed;

                g_AreaCameraY = 0x6200;
                g_AreaTileOriginY -= 0x1E;
                *target -= 0x1E0000;
                *focus -= 0x1E0000;
                *party -= 0x1E0000;
                Area_CellRefreshGrid();
            }
            count = D_801448EE;
            count--;
            D_801448EE = count;
            if (count == 0) {
                g_ScriptVars[3] = 0x1C;
                D_801448EE      = 0xF;
                *step           = 1;
            }
            break;
        case 1:
            count = D_801448EE;
            count--;
            D_801448EE = count;
            if (count == 0) {
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_AFTER_SAMPLES, 0x120000, 0x460000, AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_SceneEventState.mode = 0;
                *step                  = 0;
            }
            break;
        case 10:
            if (g_AreaCameraY == 0x6C00) {
                s32* target = &g_AreaScrollTargetY;
                s32* focus  = &g_AreaFocus.y.fixed;
                s32* party  = &g_PartyPos.y.fixed;

                g_AreaCameraY = 0x4E00;
                g_AreaTileOriginY += 0x1E;
                *target += 0x1E0000;
                *focus += 0x1E0000;
                *party += 0x1E0000;
                Area_CellRefreshGrid();
            }
            count = D_801448EE;
            count--;
            D_801448EE = count;
            if (count == 0) {
                g_ScriptVars[3] = 0x1C;
                D_801448EE      = 0xF;
                *step           = 11;
            }
            break;
        case 11:
            count = D_801448EE;
            count--;
            D_801448EE = count;
            if (count == 0) {
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_AFTER_SAMPLES, 0x310000, 0x600000, AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_SceneEventState.mode = 0;
                *step                  = 0;
            }
            break;
    }
}

MATCH static void func_801F2E58(s32 state) {
    s32 mode;

    g_AreaCameraAngle.vx = 256;
    g_AreaCameraOffsetZ  = 0x100;
    g_AreaCameraAngle.vz = 0;
    g_AreaCameraAngle.vy = 0;
    mode                 = 1;
    if ((u8)state == 0) {
        g_PartyActors[0].pos.x.fixed = TO_COORD(4) + COORD_HALF;
        g_AreaFocus.y.fixed          = TO_COORD(10);
        g_PartyActors[0].unk_77      = 1;
        mode                         = 0;
    } else {
        g_PartyActors[0].pos.x.fixed = TO_COORD(4) + COORD_HALF;
        g_AreaFocus.y.fixed          = TO_COORD(100);
        g_PartyActors[0].unk_77      = 2;
    }
    Area_ScrollStartRoute(mode);
    D_801448EE             = 0x96;
    g_SceneEventState.mode = 0x27;
    g_SceneEventState.step = state;
}

MATCH void func_801F2F24(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 88)) {
        if (g_GameLastCellType == 1) {
            func_801F2E58(0xA);
        } else if (g_GameLastCellType == 2) {
            func_801F2E58(0);
        }
    }
}
