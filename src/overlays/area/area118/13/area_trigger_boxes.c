/* area118: code that recurs in other area overlays. */
#include "area118_13.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

MATCH static u8 func_801F4C08(u8 member) {
    AREA_FIND_TRIGGER_BOX_DO(member, D_801F5994, 0);
}

#define AREA_TRIGGER_WALK_FUNC  func_801F4CD0
#define AREA_TRIGGER_FIND_BOX   func_801F4C08
#define AREA_TRIGGER_BOX_TABLE  D_801F5994
#define AREA_TRIGGER_DIR_TABLE  D_801F5998
#define AREA_TRIGGER_FLAG_TABLE D_801F5999
#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

MATCH s32 func_801F502C(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i    = 0;
    x    = x & BYTE_MASK;
    y    = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i <= 0; i++, off += 4) {
        if (x == D_801F59E0[off] && y == D_801F59E1[off] && D_801F59E2[off] == *mode) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, D_801F59E3[i * 4]);
    Scene_StartToggleLock(0xF);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    return 1;
}
