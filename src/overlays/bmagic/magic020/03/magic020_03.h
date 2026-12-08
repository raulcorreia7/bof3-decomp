#ifndef OVERLAY_BMAGIC_MAGIC020_03_H
#define OVERLAY_BMAGIC_MAGIC020_03_H

/* The bmagic/magic020/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

/* D_801EEC3C */
extern u8 g_BMagicDisembowelSlashSheets[];

/* func_800AFB48 */
u32 Battle_CopyCellPalette(PartyMember* battler);

void BMagic_DisembowelStart(void);
void BMagic_DisembowelDarken(void);
void BMagic_DisembowelFlashFade(void);
void BMagic_DisembowelEnd(void);
void Effect_StartPlaying(void);
void Effect_PlayOnce(void);

#endif
