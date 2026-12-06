#ifndef OVERLAY_BMAGIC_MAGIC062_03_H
#define OVERLAY_BMAGIC_MAGIC062_03_H

/* The bmagic/magic062/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "overlays/battle/battle/15/battle_15.h"

extern StepHandlers6 D_801EEC04;

extern s16 g_ScratchPadHalves;
extern s16 D_1F800004;

/* g_BMagicCelerityAuraStepHandlers */
/* D_801F0C18 */
extern Callback g_BMagicCelerityAuraStepHandlers[];
/* func_801EF2F0 */
void            BMagic_CelerityAddStat(s32 stat_index);

/* func_801F026C */
void      BMagic_SteroidsSpikeDraw(void);
/* The modifier byte of each action record (0x14-byte stride). */
/* The disc colours by effect type and ring: red, green and blue. */
extern u8 D_801F0BA4[][4][3];
extern u8 D_801F0BD4[][4][3];
/* The ring shade triple of each effect type. */
extern u8 D_801F0C04[][3];
/* func_800AF0F8 */
void      Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

/* func_801F0910 */
void BMagic_SteroidsSpikeDrawGlow(s32 shade);

void BMagic_CelerityAuraUpdate(void);
void BMagic_DispatchEffectStepAt5(void);
void BMagic_SteroidsSpikeOrbit(void);
void BMagic_SteroidsSpikeSpin(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_LaunchFromRing(void);
void Effect_StepWhileTickUnderThree(void);
void Effect_TickOnTimerZero(void);
void func_801EFD80(void);
void func_801EFE74(void);

#endif
