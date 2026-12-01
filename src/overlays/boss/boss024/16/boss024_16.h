#ifndef OVERLAY_BOSS_BOSS024_16_H
#define OVERLAY_BOSS_BOSS024_16_H

/* The boss/boss024/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS_ENEMY_SCRIPT    D_800C1B44
#define BOSS_ENEMY_STEP_DATA D_800C1B50

extern u8       D_800C1B44[];
extern u16      D_800C1B50[];
extern Callback D_800C1B94[];
extern Callback D_800C1BC4[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss024+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Boss_DoNothing(void);
void Boss_DoNothing_800C18E0(void);
void Boss_DoNothing_800C18E8(void);
void Boss_DoNothing_800C19D0(void);
void Boss_DoNothing_800C19D8(void);
void Boss_DoNothing_800C19E0(void);

#endif
