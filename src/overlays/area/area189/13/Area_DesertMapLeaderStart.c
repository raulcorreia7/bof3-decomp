#include "area189_13.h"
#include "menu/save_data.h"

/* Start the Desert of Death walk: camera, leader height and the encounter pace from the party equipment. */
/* func_801F4DE0 */
MATCH void Area_DesertMapLeaderStart(void) {
    s32 value;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    u8* flags;

    SetGeomOffset(0xA0, 0xB9);
    SetGeomScreen(0x12C);
    g_AreaCameraAngle.vx     = -0x2EE;
    SELF(Actor)->direction   = g_SaveData.return_point.facing;
    D_801492DC               = ((0x12 - g_SaveData.return_point.facing) & 0xF) << 8;
    g_AreaScrollTargetX      = LOW(SELF(Actor)->pos.x.fixed);
    g_AreaScrollTargetY      = LOW(SELF(Actor)->pos.y.fixed);
    g_AreaCameraOffsetZ      = -0xD80;
    x                        = LOW(SELF(Actor)->pos.x.fixed);
    y                        = LOW(SELF(Actor)->pos.y.fixed);
    g_AreaCameraRefreshCount = 4;
    SELF(Actor)->pos.z.fixed = func_801F4A04(x, y) << 16;
    Actor_ClearVelocity_801F5F20();
    SELF(Actor)->active_flags  = 0;
    SELF(Actor)->script_record = 0;
    g_EncounterSteps           = 0;

    value = RANDOM_MASK(0x1F) + 0x96;
    count = Party_CountOrder(PARTY_ORDER_FIELD);
    for (i = 0; i < count; i++) {
        if ((Char_CountEquipped(g_Game.members[i].character_index, EQUIP_GROUP_ACCESSORY, 0x15) & BYTE_MASK) != 0) {
            break;
        }
    }
    if (i < count) {
        value <<= 1;
    }
    for (i = 0; i < count; i++) {
        if ((Char_CountEquipped(g_Game.members[i].character_index, EQUIP_GROUP_ACCESSORY, 0x14) & BYTE_MASK) != 0) {
            break;
        }
    }
    if (i < count) {
        value >>= 1;
    }
    if (D_8014933C == 0) {
        value <<= 1;
    }
    D_80145FB8 = value;

    flags = g_SceneEventFlags;
    SYS_ClearFlag(flags, 0x75);
    SYS_ClearFlag(flags, 0x76);
    SYS_ClearFlag(flags, 0x8B);
    SYS_ClearFlag(flags, 0x8C);
    SYS_ClearFlag(flags, 0x8D);
    SYS_ClearFlag(flags, 0x8E);
    SELF(Actor)->header.step += 1;
}
