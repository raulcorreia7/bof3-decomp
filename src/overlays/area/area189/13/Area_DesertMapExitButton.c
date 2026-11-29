#include "area189_13.h"
#include "menu/save_data.h"

/* func_801F5D6C */
MATCH u8 Area_DesertMapExitButton(void) {
    u8 index;

    if ((g_PadStates[0].pressed & PADstart) != 0) {
        index                           = (D_8014933C < 1) ? 3 : 0;
        g_GameEntryAreaId               = D_801F6388[index];
        g_GameEntryPosX                 = D_801F6389[index] << 16;
        g_GameEntryPosY                 = D_801F638A[index] << 16;
        g_GameEntryFacing               = 4;
        g_SaveData.return_point.x       = SELF(Actor)->pos.x.fixed;
        g_SaveData.return_point.y       = SELF(Actor)->pos.y.fixed;
        g_SaveData.return_point.area_id = g_GameAreaId;
        g_SaveData.return_point.pending++;
        g_SaveData.return_point.facing = (SELF(Actor)->direction + D_801F62F0[rand() & 3]) & 0xF;
        Game_RequestAreaChange(g_GameEntryAreaId, g_GameEntryPosX, g_GameEntryPosY, g_GameEntryFacing);
        return 1;
    }
    return 0;
}
