#ifndef OVERLAY_SCENARIO_SCENA15_00_H
#define OVERLAY_SCENARIO_SCENA15_00_H

/* The scenario/scena15/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "battle/records.h"
#include "area/effects.h"

bool Scene_SpawnActor(u8 type, s16 angle_x, s16 angle_y, s16 angle_z, u8 layer, s32 vx);
/* func_801FDC6C */
s32  Scene_BandSpawn(s32 x, s32 y, s32 unk_06, s32 unk_07, u8 link);

/* The sprite quad Scene_GlowDrawBright and Scene_GlowDraw draw. */
#define SCENA15_SPRITE_GEOMETRY(prim, x, y)                                                                                                                                      \
    setXY4(prim, x, y, (x) + 24, y, x, (y) + 48, (x) + 24, (y) + 48);                                                                                                            \
    setUV4(prim, (u8)SELF(Actor)->screen_x - 12, (u8)SELF(Actor)->screen_y - 37, (u8)SELF(Actor)->screen_x + 12, (u8)SELF(Actor)->screen_y - 37, (u8)SELF(Actor)->screen_x - 12, \
           (u8)SELF(Actor)->screen_y + 11, (u8)SELF(Actor)->screen_x + 12, (u8)SELF(Actor)->screen_y + 11)

#define SCENA15_SPRITE_END(prim)                                                              \
    (prim)->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_ADD, 0x340, 0x100);                 \
    SetSemiTrans(prim, 1);                                                                    \
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_GT4))

/* D_801FE57C */
extern Callback D_801FE5A0[];
extern Callback D_801FE5B0[];
extern Callback D_801FE5C0[];

/* One textured cell of the scene's sprite sheet. */
typedef struct Scena15SpriteCell {
    s16 page_x; /* 0x0 */
    s16 page_y; /* 0x2 */
    u8  u;      /* 0x4 */
    u8  v;      /* 0x5 */
} Scena15SpriteCell;

ASSERT_OFFSET(Scena15SpriteCell, u, 0x4);
ASSERT_OFFSET(Scena15SpriteCell, v, 0x5);
ASSERT_SIZE(Scena15SpriteCell, 6);

extern Scena15SpriteCell D_801FE5E8[];

/* func_801F75D8 */
void            Area_AddSpark(void);
/* func_801F7FFC */
void            Scene_GlowDrawBright(s16 x, s16 y);
/* D_80143F49 */
extern u8       g_AreaScrollMode;
extern u8       D_80148660;
extern s16      D_801492DA;
extern s16      D_801492DC;
extern Callback D_801FE5CC[];
extern u8       D_801FE608[];
extern u8       D_801FE694[];

extern u8      D_801FE6C8[];
extern s8      D_801FE6E8[];
extern u8      D_801FE71C[];
/* The scene band's velocity. */
extern Vec3S32 D_801FE738;
extern u8      D_801FE748;
extern u8      D_801FE74C;
extern u8      D_801FE750;
extern u8      D_801FE754;

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_SelectFrameHandler1(void);

void Scene_BandFlash(void);
void Scene_BandGrow(void);
void Scene_BandShrink(void);
void Scene_BandStart(void);
void Scene_ClearActor(void);
void Scene_DarkenPartyRun(void);
void Scene_DarkenRun(void);
void Scene_GlowFadeIn(void);
void Scene_GlowFadeOut(void);
void Scene_GlowFollow(void);
void Scene_ModeIdle_801F79BC(void);
void Scene_PartySetup(void);
void Scene_TintFadeInStep(void);
void Scene_TintFadeOutStep(void);
void func_801F783C(void);
void func_801F7AEC(void);
void func_801F8618(void);
void func_801F87F8(void);
void func_801F8874(void);
void func_801F8930(void);
void func_801F8D30(void);
void func_801F8EA8(void);
void Scene_CharacterSwapRun(void);
void Scene_Mode2Run(void);
void Scene_Mode6Run(void);
void Scene_ModeIdle(void);
void Scene_TeepoMyriaFightsRun(void);
void func_801FA9DC(void);
void func_801FAFA8(void);

void func_801F32D4(void);
/* sig-kept: the retail callers compare the word result without a u16 mask. */
s32  func_801ACE9C(s32 index);

#endif
