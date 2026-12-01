#ifndef OVERLAY_BMAGIC_MAGIC042_03_H
#define OVERLAY_BMAGIC_MAGIC042_03_H

/* The bmagic/magic042/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern StepHandlers5 g_BMagicBurstFlareStepHandlers;
/* D_801EFB74 */
extern Pos2          g_BMagicBurstCharacterOffsets[][2];
/* D_801EFBCC */
extern Pos2          g_BMagicBurstFormOffsets[][2];
/* D_801EFC24 */
extern u8            g_BMagicBurstFormTypes[];

void BMagic_BurstFlareEnd(void);
void BMagic_BurstFlareGrow(void);
void BMagic_BurstFlareLengthen(void);
void BMagic_BurstFlareOpen(void);
void BMagic_BurstFlareStart(void);

void BMagic_BurstFlareUpdate(void);

#endif
