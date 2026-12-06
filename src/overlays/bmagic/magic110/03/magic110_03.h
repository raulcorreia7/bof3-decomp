#ifndef OVERLAY_BMAGIC_MAGIC110_03_H
#define OVERLAY_BMAGIC_MAGIC110_03_H

/* The bmagic/magic110/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The scratch shade the screen fade draws with. */
extern s16           D_1F800004;
extern StepHandlers6 D_801EEC04;

/* D_801F0478 */
extern Callback g_BMagicRagnarokSpriteChildStepHandlers[];
extern Callback D_801F049C[];

/* Six points. */
extern Offset2 D_801F04A4[6];

/* func_801EF148 */

void func_801F0138(void);

/* func_801F01E8 */

void BMagic_RagnarokRingGrow(void);
void BMagic_RagnarokRingInit(void);
void BMagic_RagnarokSparkInit(void);
void BMagic_RagnarokSpriteClimb(void);
void BMagic_RagnarokSpriteInit(void);
void BMagic_RagnarokSpriteLeave(void);
void BMagic_RagnarokSpriteRise(void);
void Effect_CountDownTimerStep(void);
void Effect_StepWhileTickUnderThree(void);
void Effect_TickOnTimerZero(void);
void func_801F00D8(void);

#endif
