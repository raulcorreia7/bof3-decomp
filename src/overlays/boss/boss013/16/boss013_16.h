#ifndef OVERLAY_BOSS_BOSS013_16_H
#define OVERLAY_BOSS_BOSS013_16_H

/* The boss/boss013/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8          D_800C25D8[];
extern u8          D_800C25E4[];
extern u8          D_800C25F0[];
extern u8          D_800C25FC[];
extern u16         D_800C2608[];
extern u16         D_800C2610[];
extern u16         D_800C2618[];
extern Callback    D_800C2650[];
extern Callback    D_800C265C[];
extern u8          D_800C26E0;
extern u8          D_80146322;
/* The selection-type byte: battle/records.h names the cell as g_Battle.active_battler but declares only the 6375 byte. */
extern u8          D_80181B11;
extern PartyMember D_801EB860;

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss013+16.toml. */

/* func_800C18FC */
void func_800C18FC(s32 mode);

void Boss_DoNothing(void);
void func_800C1934(void);
void func_800C1A04(void);
void Boss_DoNothing_800C1CBC(void);
void func_800C1B4C(void);
void func_800C1C4C(void);
void Boss_DoNothing_800C2004(void);
void func_800C1E90(void);
void func_800C1F24(void);

void Battle_EnemyEndEscape(void);

#endif
