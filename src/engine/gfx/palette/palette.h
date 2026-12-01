#ifndef OVERLAY_GFX_PALETTE_H
#define OVERLAY_GFX_PALETTE_H

#include "types.h"

void        GFX_PaletteReset(void);
void        GFX_PaletteCopy(s32 slot);
void        GFX_PaletteResetFades(void);
extern void GFX_PaletteFreeSlot(s32 slot);
void        GFX_PaletteFreeSlotOwner(void* owner);
extern void GFX_PaletteFreeAllSlots(void);
void        GFX_PaletteLoad(u8* dest, s32 field);
s32         GFX_PaletteAllocFade(void* owner, s32 red, s32 green, s32 blue, s32 fade_flags);
void        GFX_PaletteFreeFade(u8 index);
void        GFX_PaletteFreeFadeTarget(void* owner);
u8          GFX_PaletteMarkCells(u8 mode, u8 value, u8 search);
u8          GFX_PaletteFindFreeCell(u8 mode);
u8          GFX_PaletteFindCell(u8 value);
void        GFX_PaletteUploadRows(void);
void        GFX_PaletteUpdateAnimations(void);
u8          GFX_PaletteStartAnimation(u8* owner, u8* source_table);
void        GFX_PaletteStepAnimation(u8 palette_slot);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_GFX_PALETTE_H_LOCAL)
#define OVERLAY_GFX_PALETTE_H_LOCAL

void GFX_PaletteCopyAnimationColors(GraphicsPaletteAnimation* slot);
void GFX_PaletteUpload(void);

#endif
