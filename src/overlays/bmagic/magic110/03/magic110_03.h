#ifndef OVERLAY_BMAGIC_MAGIC110_03_H
#define OVERLAY_BMAGIC_MAGIC110_03_H

/* The bmagic/magic110/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The scratch shade the screen fade draws with. */
extern s16           D_1F800004;
extern StepRoutines6 D_801EEC04;

/* D_801F0478 */
extern Callback g_BMagicRagnarokSpriteChildRoutines[];
extern Callback D_801F049C[];

/* Six points. */
extern Offset2     D_801F04A4[6];
extern MagicModule g_BMagicModule;

/* func_801EF148 */

void BMagic_RagnarokDrawScreenTint(void);

void func_801F0138(void);

/* func_801F01E8 */

void BMagic_RagnarokDrawSpark(void);

#endif
