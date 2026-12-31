/* The actor scroll step and the rise to the ground. */
#include "engine/slus/slus.h"

/* Advances the scratchpad work cursor, refreshes the staged view, and switches the active stream record when the cursor expires and the limit reaches the next script position. */
/* func_8015C750 */
MATCH s8 Actor_StepScroll(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    s16 limit;

    COORD_INT(SELF(Actor)->pos.z) += (SELF(Actor)->vel.z >> 8);
    SELF(Actor)->vel.z = SELF(Actor)->vel.z + vz_delta;
    Area_ScrollAdvance(COORD_INT(g_PartyPos.z));
    SELF(Actor)->counter = SELF(Actor)->counter - 1;
    limit                = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
    if (SELF(Actor)->vel.z < 0 && limit > COORD_INT(SELF(Actor)->pos.z)) {
        COORD_INT(SELF(Actor)->pos.z) = (u16)limit;
        Area_ScrollAdvance(limit);
        /* FAKE: the single-pass block homes flags in s1 and entry in s2. */
        do {
            if (flags & 0x2) {
                SELF(Actor)->vars[1] = 0;
            }
        } while (0);
    }
    if (SELF(Actor)->counter == 0) {
        if (SELF(Actor)->param.value != 0) {
            if (PORT_EXPR(0, ReadU8(g_RouteSpeedScale, ROUTE_SPEED_SCALE_COUNT, ((ScriptState*)entry)->move_mode, 0) ==
                                 0)) {
                SELF(Actor)->counter     = 1;
                SELF(Actor)->param.value = 0;
                return 1;
            }
            SELF(Actor)->counter     = 0x10 / (s32)g_RouteSpeedScale[((u8*)entry)[4]];
            SELF(Actor)->param.value = SELF(Actor)->param.value - 1;
        } else {
            if (limit >= COORD_INT(SELF(Actor)->pos.z)) {
                /* FAKE: plain word view keeps the g_AreaScrollTargetY load after the x store. */
                LOW(SELF(Actor)->pos.x.fixed) = g_AreaScrollTargetX;
                COORD_INT(SELF(Actor)->pos.z) = limit;
                SELF(Actor)->pos.y.fixed      = g_AreaScrollTargetY;
                Area_ScrollAdvance(limit);
                SELF(Actor)->vars[1] = 0;
                return 0;
            }
            SELF(Actor)->counter = 1;
        }
    }
    return 1;
}

/* Adds the work record's 0x14 speed accumulator high byte to the 0x3E distance counter, advances the accumulator by the signed step and measures the distance to the record coordinates. */
/* func_8015C940 */
MATCH s8 Actor_RiseToGround(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    s16 distance;

    COORD_INT(SELF(Actor)->pos.z) += (SELF(Actor)->vel.z >> 8);
    SELF(Actor)->vel.z = SELF(Actor)->vel.z + vz_delta;
    distance           = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (COORD_INT(SELF(Actor)->pos.z) < distance) {
        COORD_INT(SELF(Actor)->pos.z) = (u16)distance;
        SELF(Actor)->vars[1]          = 0;
        return 0;
    }
    return 1;
}
