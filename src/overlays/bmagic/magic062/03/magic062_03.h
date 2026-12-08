#ifndef OVERLAY_BMAGIC_MAGIC062_03_H
#define OVERLAY_BMAGIC_MAGIC062_03_H

/* The bmagic/magic062/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "overlays/battle/battle/15/battle_15.h"

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

extern s16 g_ScratchPadHalves;
extern s16 D_1F800004;

/* func_801F026C */
void      BMagic_BuffSpikeDraw(void);
/* The modifier byte of each action record (0x14-byte stride). */
/* The disc colours by effect type and ring: red, green and blue. */
extern u8 g_BMagicCelerityOuterColors[][4][3];
extern u8 g_BMagicCelerityInnerColors[][4][3];
/* The ring shade triple of each effect type. */
extern u8 g_BMagicCelerityGlowColors[][3];
/* func_800AF0F8 */
void      Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

/* func_801F0910 */
void BMagic_BuffSpikeDrawGlow(s32 shade);

void BMagic_BuffSpikeOrbit(void);
void BMagic_BuffSpikeSpin(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_LaunchFromRing(void);
void Effect_StepWhileTickUnderThree(void);
void Effect_TickOnTimerZero(void);

void BMagic_CelerityStart(void);
void Effect_ReplacePaletteFade(void);
void Effect_BrightenPalette(void);
void Effect_NextStep(void);
void BMagic_CelerityApply(void);
void BMagic_CelerityEnd(void);

#endif
