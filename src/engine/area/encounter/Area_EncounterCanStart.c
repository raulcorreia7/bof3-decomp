#include "engine/game/00/game_00.h"

MATCH s32 Area_EncounterCanStart(void) {
    Actor* rec;
    Actor* work;
    s32    i;
    u32    value;
    u8     ok;
    s32    x;
    s32    dy;

    if (g_Game.flags & 0x20) {
        D_80145FB8 = 0;
    }
    if (FIELD(u8, Area_EncounterFindZone(g_Game.members[0].pos.x.part.integer, g_Game.members[0].pos.y.part.integer), 0x4u) == 0) {
        D_80145FB8 = 0;
    }
    if (D_80145FB8 == 0) {
        return 0;
    }
    if (g_Game.members[0].u.field.counter.unsigned_value < 4) {
        value = ((u16)g_EncounterSteps * 7) / 10;
    } else {
        value = (u16)g_EncounterSteps;
    }
    if (value < D_80145FB8) {
        return 0;
    }
    if (g_Game.members[0].status.field.flags.unsigned_value & AREA_LOAD_FLAG_WORLD_MAP) {
        return 0;
    }
    if (!(g_GameRequestFlags & AREA_LOAD_FLAG_WORLD_MAP) && g_SysDrawTime >= 0xF1) {
        return 0;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Game.members[i].header.flags & ACTOR_FLAG_HIDDEN) {
            return 0;
        }
    }
    if (!(g_GameRequestFlags & AREA_LOAD_FLAG_WORLD_MAP)) {
        work = SELF(Actor);
        ok   = Area_EncounterBuild(4, 0);
        SELF_SET(work);
        if (ok != 0) {
            for (i = 0; i < g_Game.party_size; i++) {
                ok = Area_CellTestCorners(g_AreaEncounterPlacement.party[i].x.fixed, g_AreaEncounterPlacement.party[i].y.fixed, D_80181B1C[g_PartyBattleOrder[i]], 0x10, 1);
                if (ok == 0) {
                    break;
                }
            }
        }
        return ok;
    }
    rec   = SELF(Actor);
    value = rec->pos.y.fixed;
    /* x holds the step count, then the x sum. */
    x     = rec->timer;
    dy    = rec->vel.y * x;
    x     = rec->pos.x.fixed + rec->vel.x * x;
    return (AREA_CELL_CODE_S16(FIX_INT(x), (value + dy) >> 16) & BYTE_MASK) == 0;
}
