#ifndef OVERLAY_BATTLE_BATL_END_00_H
#define OVERLAY_BATTLE_BATL_END_00_H

#include "overlays/battle/battle.h"
#include "menu/save_data.h"
#include <stdio.h>

FAKE_ALIAS_DECL(u16 D_801463B4);
/* D_80148628 and D_8014862A declared in menu/panel.h. */
FAKE_ALIAS_DECL(char D_80149118[]);
extern const char    D_801EEC04[];
extern const char    D_801EEC40[4];
extern const char    D_801EEC44[];
extern const char    D_801EEC48[];
extern const char    D_801EEC4C[];
extern const char    D_801EEC50[];
/* Sets the reward list's first entry. */
void                 func_801DE9A8(u8 entry);
/* func_801EF928 */
u16                  Battle_GetLevelUpGain(s32 id, s32 flag);
/* The battle panel helpers of BATTLE.EMI: a corner or edge shape and the two frame lines. */
void                 func_801D9AB4(s16 x, s16 y, s32 shape, s32 shade);
void                 func_801DA5A8(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
void                 Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
extern GuestCallback g_BattleVictoryStepHandlers[];
extern GuestCallback g_BattleVictoryExpModeHandlers[];
extern GuestCallback g_BattleVictoryLevelUpModeHandlers[];
extern GuestCallback g_BattleVictoryRewardsModeHandlers[];
extern char          g_BattleZennyUnitText[];
extern u8            g_BattleItemIconTextures[]; /* item icon texture index, by Item_GetIcon result */

#endif
