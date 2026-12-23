/* The zenny spend and add. */
#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Subtracts amount from the g_SaveData.zenny counter when it is large enough, reporting success. unused is unused; every caller passes 0. */
/* func_8016663C */
MATCH bool Party_SpendZenny(u32 amount, s32 unused) {
    u32  held;
    s32  remaining;
    u32* zenny;

    HOOK_FUNC(HOOK_FUNC_PARTY_SPEND_ZENNY, bool, amount);
    zenny = &g_SaveData.zenny;

    held = zenny[0];
    if (held >= amount) {
        remaining = held - amount;
        zenny[0]  = remaining;
        return 1;
    }
    return 0;
}

/* Adds amount to the g_SaveData.zenny accumulator (and to D_80145030 when skip_earned is zero), clamping the accumulator at 0x98967F. */
/* func_8016666C */
MATCH s32 Party_AddZenny(s32 amount, s32 skip_earned) {
    u32  sum;
    u32* zenny;
    u32  limit;
    u32  saturated;

    HOOK_FUNC(HOOK_FUNC_PARTY_ADD_ZENNY, s32, amount, skip_earned);
    zenny = &g_SaveData.zenny;

    limit     = HOOK_VALUE(HOOK_LIMIT_ZENNY, HOOK_CAP(zenny, 0x98967FU));
    sum       = Seam_AddSatU32(zenny[0], amount, 0xFFFFFFFFU);
    saturated = sum > limit ? limit : sum;
    zenny[0]  = saturated;
    if ((skip_earned & BYTE_MASK) == 0) {
        g_TotalZennyEarned = Seam_AddSatU32(g_TotalZennyEarned, amount, 0xFFFFFFFFU);
    }
    HOOK_ZENNY_CAP_AND_RETURN(zenny, sum);
    if (limit < sum) {
        zenny[0] = limit;
        return 0;
    }
    return 1;
}
