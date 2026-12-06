#ifndef OVERLAY_BMAGIC_MAGIC001_00_H
#define OVERLAY_BMAGIC_MAGIC001_00_H

/* The bmagic/magic001/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* battle/battle/15: the sprite cell of a battle record, and its copies into the cell rows. */
/* func_800AFB48 */
u32  Battle_CopyCellPalette(void* record);
/* func_800AFAB8 */
void Battle_ClearCellPaletteEntry(void* record);

extern const StepHandlers11 D_801EEC10;
/* D_801EEC3C */
extern const StepHandlers3  g_BMagicNueStompJumpStepHandlers;
extern const Callback       D_801EEC48[];

static inline void BMagic_ClearWorkFlagsAndStep(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        func_800AFC54();
        BATTLE_ACTIVE_WORK->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(PartyMember)->header.mode += 1;
    }
}

void BMagic_NueStompChildRun(void);
void BMagic_NueStompJumpChildRun(void);

void BMagic_NueStompChildBegin(void);
void BMagic_NueStompChildBounce(void);
void BMagic_NueStompChildCrouch(void);
void BMagic_NueStompChildDim(void);
void BMagic_NueStompChildDrop(void);
void BMagic_NueStompChildFade(void);
void BMagic_NueStompChildLand(void);
void BMagic_NueStompChildLeap(void);
void BMagic_NueStompChildRise(void);
void BMagic_NueStompChildStomp(void);
void func_801EF408(void);
void BMagic_NueStompEndWhenChildDone_801EFA14(void);
void BMagic_NueStompJumpChildBegin(void);
void BMagic_NueStompJumpChildDim(void);
void BMagic_NueStompJumpChildFade(void);
void BMagic_NueStompJumpChildHover(void);
void BMagic_NueStompJumpChildReturn(void);
void BMagic_NueStompJumpChildRise(void);
void BMagic_NueStompJumpStart(void);
void Effect_PrimeTintOnScriptReady(void);
void Effect_StartPlaying_801EFA84(void);

#endif
