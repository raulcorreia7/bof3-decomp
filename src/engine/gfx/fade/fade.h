#ifndef OVERLAY_GFX_FADE_H
#define OVERLAY_GFX_FADE_H

#include "types.h"

void GFX_FadeToBlack(void);
void GFX_FadeFromBlack(void);
void GFX_FadeToBlackFast(void);
void GFX_FadeFromBlackFast(void);
void GFX_FadeToBlackSlow(void);
void GFX_FadeFromBlackSlow(void);
void GFX_FadeToBlackFront(void);
void GFX_FadeFromBlackFront(void);
void GFX_FadeToWhite(void);
void GFX_FadeFromWhite(void);
void GFX_ZoomToBlackSlow(void);
void GFX_ZoomFromBlackSlow(void);
void GFX_StartBlackFade(void);
void GFX_FadeToBlackSlower(void);
void GFX_FadeFromBlackSlower(void);
void GFX_FadeToWhiteSlower(void);
void GFX_FadeFromWhiteSlower(void);
void GFX_ZoomToBlackSlower(void);
void func_8014F2F0(void);
void GFX_FadeToBlackSlowest(void);
void GFX_SpinToBlack(void);
void GFX_FadeRunBlack(s32 delta, s32 semi_trans, s32 order);
void GFX_FadeRunWhite(s32 delta, s32 semi_trans, s32 order);
s32  GFX_FadeUpdateScreen(u16* level, s32 delta, char semi_trans, u32 order, u8 blend_mode);

#endif
