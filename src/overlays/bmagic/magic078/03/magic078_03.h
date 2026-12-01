#ifndef OVERLAY_BMAGIC_MAGIC078_03_H
#define OVERLAY_BMAGIC_MAGIC078_03_H

/* The bmagic/magic078/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The ring angles the leech bands step through. */
extern s32 D_801F089C[];
extern s32 D_801F08B8[];

/* func_800AF0F8 */
void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

void BMagic_LeechPowerOrbTask(void);
void BMagic_LeechPowerRamp(void);
void BMagic_LeechPowerShellAim(void);
void BMagic_LeechPowerShellEnd(void);
void BMagic_LeechPowerShellGrow(void);
void BMagic_LeechPowerShellTask(void);
void BMagic_LeechPowerShellWaitOrb(void);
void BMagic_LeechPowerSignal(void);
void Effect_CountDownAndStep(void);
void BMagic_LeechPowerOrbEnd(void);
void BMagic_LeechPowerOrbMerge(void);
void BMagic_LeechPowerWaitOwner(void);
void Effect_PlayCueAtTick(void);
void Effect_PlayCueOnTimeout(void);
void func_801F014C(void);

#endif
