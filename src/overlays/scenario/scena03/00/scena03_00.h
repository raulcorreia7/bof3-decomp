#ifndef OVERLAY_SCENARIO_SCENA03_00_H
#define OVERLAY_SCENARIO_SCENA03_00_H

/* The scenario/scena03/00 overlay's local declarations. */
#include "overlays/scenario/scenario.h"
#include "engine/game/00/game_00.h"

/* The line record Scene_RayDrawLine draws at +0x0C of the task row. */
typedef struct Scena03Line {
    s16   radius;      /* +0x00 */
    s16   yaw;         /* +0x02 */
    s16   pitch;       /* +0x04 */
    s16   start_scale; /* +0x06 */
    s16   end_scale;   /* +0x08 */
    RGBU8 color;       /* +0x0A */
} Scena03Line;

ASSERT_OFFSET(Scena03Line, start_scale, 0x06);
ASSERT_OFFSET(Scena03Line, color, 0x0A);
ASSERT_SIZE(Scena03Line, 0x0E);

/* The ray actor keeps its line record over its velocity, at +0x0C of the task row. */
#define SCENE_RAY_LINE ((Scena03Line*)&SELF(Actor)->vel)

typedef struct Scena03Quad {
    Vec3S32 pos;        /* +0x00 centre */
    VECTOR  corner[4];  /* +0x0C the centre plus a rotated offset, placed by Scene_ArmBuildQuad */
    s16     angle;      /* +0x4C offset direction */
    s16     rotation_y; /* +0x4E */
    s16     rotation_z; /* +0x50 */
    s16     length;     /* +0x52 offset length */
} Scena03Quad;

ASSERT_OFFSET(Scena03Quad, pos, 0x00);
ASSERT_OFFSET(Scena03Quad, corner, 0x0C);
ASSERT_OFFSET(Scena03Quad, angle, 0x4C);
ASSERT_OFFSET(Scena03Quad, length, 0x52);
ASSERT_SIZE(Scena03Quad, 0x54);

extern s8       D_80144EA0;
extern u8       D_80144EA2;
extern u8       D_80144F5B;
extern u8       D_80144F5C;
extern u8       D_80144F5F;
extern u16      D_8014600E;
extern u8       D_801468E4[];
extern s16      D_801492DA;
/* D_801FCF24 */
/* D_801FCF30 */
extern u8       g_SceneAfterimageSetup[];
/* D_801FCF40 */
extern s16      g_SceneGlyphBlitX;
/* D_801FCF42 */
extern s16      g_SceneGlyphBlitY;
/* D_801FCF5C */
extern u8       g_SceneFadePairSetup[];
/* D_801FCF70 */
extern Callback g_SceneBurstArmHandlers[];
/* D_801FCF88 */
extern Callback g_SceneBurstHandlers[];
/* D_801FCF94 */
extern Callback g_SceneEmitterHandlers[];
/* D_801FCFA0 */
extern Callback g_SceneRayHandlers[];
/* D_801FCFAC */
extern Callback g_SceneDiscHandlers[];

/* D_801FD00C */

/* D_801FD004 */
extern s8       g_SceneSlowTremorSteps[4];
/* D_801FD008 */
extern s8       g_SceneFastTremorSteps[2];
/* D_801FD030 */
extern u8       g_SceneWyndiaCellTriggers;
/* D_801FD038 */
extern Callback g_SceneWyndiaCellHandlers[];

/* The camera nudges of 270.c: step the scroll words by the table entry picked with the low bits of the facing counter. They differ only in table and mask. */
#define SCENA03_NUDGE_SCROLL(table, mask)                     \
    do {                                                      \
        u16* scroll;                                          \
        u16  dir;                                             \
                                                              \
        dir    = g_ScenarioState.timer & (mask);              \
        scroll = (u16*)&g_Game.members[0].pos.z.part.integer; \
        *scroll += (table)[dir] * 16;                         \
        D_8014600E += (table)[dir] * 16;                      \
    } while (0)

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F8DE4 */
void Scene_InitWyndiaChapter(void);
void Party_JoinNinaYoung(void);
void Party_ResetToRyuYoung(void);
void Scene_PromptBoumoreBurst(void);
void Scene_RemoveNina(void);

#endif
