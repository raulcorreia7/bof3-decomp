#ifndef OVERLAY_BMAGIC_MAGIC001_00_H
#define OVERLAY_BMAGIC_MAGIC001_00_H

/* The bmagic/magic001/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* battle/battle/15: the sprite cell of a battle record, and its copies into the cell rows. */
/* func_800AFB48 */
u32  Battle_CopyCellPalette(void* record);
/* func_800AFAB8 */
void Battle_ClearCellPaletteEntry(void* record);

extern StepHandlers11 D_801EEC10;
/* D_801EEC3C */
extern StepHandlers3  g_BMagicNueStompJumpStepHandlers;
extern Callback       D_801EEC48[];

static inline void BMagic_ClearWorkFlagsAndStep(void) {
    if (SELF(PartyMember)->param.tick == 0) {
        func_800AFC54();
        BATTLE_ACTIVE_WORK->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(PartyMember)->header.mode += 1;
    }
}

void BMagic_NueStompChildRun(void);
void BMagic_NueStompJumpChildRun(void);

#endif
