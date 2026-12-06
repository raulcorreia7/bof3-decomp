#ifndef OVERLAY_BMAGIC_MAGIC065_00_H
#define OVERLAY_BMAGIC_MAGIC065_00_H

/* The bmagic/magic065/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The enemy row's steal cells: the first drop's item and rate and the live agility, one 0x118-byte row per enemy. */
typedef struct EnemyStealRow {
    u16 item;
    u8  rate;
    u8  pad_03;
    u8  pad_04[0x0C];
    u16 agility;
    u8  pad_12[0x106];
} EnemyStealRow;

ASSERT_SIZE(EnemyStealRow, 0x118);

extern EnemyStealRow       D_801EB6C8[];
extern u8                  D_801EC2E4;
extern BattleEffect        D_801EC330[];
extern StepHandlers4       D_801EEC04;
/* D_801EEC14 */
extern const StepHandlers4 g_BMagicPilferCloneStepHandlers;
/* The drop chance of each rate index. */
extern s8                  D_801EF508[];

void func_801DE8C0(s32 arg0, s32 arg1, s32 arg2);
u32  func_801E590C(u32 mode, u32 effect_type);
void BMagic_SetTextItemName(u8 item_id, u8 category);

void BMagic_PilferCloneMarkDamaged(void);
void BMagic_PilferCloneRun(void);
void Effect_End(void);
void Effect_SetDuration(void);

#endif
