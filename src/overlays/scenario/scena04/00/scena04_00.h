#ifndef OVERLAY_SCENARIO_SCENA04_00_H
#define OVERLAY_SCENARIO_SCENA04_00_H

/* The scenario/scena04/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

/* One 0x28-byte row of SceneParticlePathWork.particles; a row is free while life is 0. */
typedef struct SceneParticle {
    VECTOR pos;      /* +0x00 */
    VECTOR velocity; /* +0x10 */
    s32    unk_20;   /* +0x20 */
    u8     unk_24;   /* +0x24 */
    u8     life;     /* +0x25 */
    u8     pad[2];   /* +0x26 */
} SceneParticle;

ASSERT_OFFSET(SceneParticle, velocity, 0x10);
ASSERT_OFFSET(SceneParticle, life, 0x25);
ASSERT_SIZE(SceneParticle, 0x28);

/* One 0x18-byte cross-section of the vertical box the scene's step draws: its corner point, a spare word, then the two half extents the four corners add to the point's y and z. */
typedef struct SceneBoxEdge {
    VECTOR pos;    /* 0x00 */
    s32    half_y; /* 0x10 */
    s32    half_z; /* 0x14 */
} SceneBoxEdge;

ASSERT_OFFSET(SceneBoxEdge, half_y, 0x10);
ASSERT_OFFSET(SceneBoxEdge, half_z, 0x14);
ASSERT_SIZE(SceneBoxEdge, 0x18);

/* The box Scene_BoxFillVertices stamps the eight corners of: one cross-section at the actor's velocity words and one at the actor's words from 0x24. */
typedef struct SceneBox {
    SceneBoxEdge near; /* 0x00 */
    SceneBoxEdge far;  /* 0x18 */
} SceneBox;

ASSERT_OFFSET(SceneBox, far, 0x18);
ASSERT_SIZE(SceneBox, 0x30);

/* One point of the path func_801F77EC builds in the area work memory. */
typedef VECTOR ScenePathPoint;

ASSERT_OFFSET(ScenePathPoint, vy, 0x04);
ASSERT_OFFSET(ScenePathPoint, vz, 0x08);
ASSERT_SIZE(ScenePathPoint, 0x10);

/* The work area: the area focus point, then the path points. */
typedef struct ScenePath {
    VECTOR         focus; /* 0x00 */
    ScenePathPoint points[8];
} ScenePath;

ASSERT_OFFSET(ScenePath, points, 0x10);
ASSERT_SIZE(ScenePath, 0x90);

/* The particles fly from the path's focus toward its points: the particle pool, then the path. */
typedef struct SceneParticlePathWork {
    SceneParticle particles[128]; /* 0x0000, 128 rows of 0x28, ends at 0x1400 */
    ScenePath     path;           /* 0x1400 */
} SceneParticlePathWork;

ASSERT_OFFSET(SceneParticlePathWork, path, 0x1400);

#define SCENE_PARTICLE_PATH_WORK AREA_WORK_AS(SceneParticlePathWork)
extern s8 D_80144EA8;

/* The eight 16-byte path points the scene's quad draws from: Scene_BoxFillVertices stamps the box's eight corners into D_801FA240 and Scene_BoxDrawQuad draws them. */
extern ScenePathPoint D_801FA240[];

/* The five 0x20-byte segment keys Scene_BoxDrawLines draws: a start and an end 16.16 point with a spare word after each. func_801F747C seeds the start x through the D_801FA2C0 pointer and every other word through its own absolute name; retail does the same, so a record view would not reproduce the bytes (needs: scena04 owner). */
extern s32 D_801FA2C0[];
extern s32 D_801FA2C4;
extern s32 D_801FA2C8;
extern s32 D_801FA2D0;
extern s32 D_801FA2D4;
extern s32 D_801FA2D8;
extern s32 D_801FA2E4;
extern s32 D_801FA2E8;
extern s32 D_801FA2F0;
extern s32 D_801FA2F4;
extern s32 D_801FA2F8;
extern s32 D_801FA304;
extern s32 D_801FA308;
extern s32 D_801FA310;
extern s32 D_801FA314;
extern s32 D_801FA318;
extern s32 D_801FA324;
extern s32 D_801FA328;
extern s32 D_801FA330;
extern s32 D_801FA334;
extern s32 D_801FA338;
extern s32 D_801FA344;
extern s32 D_801FA348;
extern s32 D_801FA350;
extern s32 D_801FA354;

extern s32 D_801FA358;
extern u8  g_PartyFieldOrder;
extern u8  D_80144F5B;
extern u8  D_80144F5C;
extern u8  D_80144F5E;
extern u8  D_80144F5F;
/* kept: the four script-variable bytes as one word; the byte view makes a store reload the area id, and the g_ScriptVarsWord global of game/script.h shifts the image. */
#define g_ScriptVarsWord (*(s32*)&g_ScriptVars)

/* The spawned-actor row fields Scene_MomoTowerHandOver stamps: the flag byte, the type byte, the camera angle and the layer, one record each 0x74 bytes apart. */
extern u8  D_80143FC8[];
extern u8  D_80143FCD[];
extern u8  D_80143FD1[];
extern u8  D_8014402C[];
extern u8  D_80144030[];
extern u8  D_80144034[];
extern s32 D_80146954;
/* The start-menu panel: its value, its request flag and its step byte. */
extern s8  D_8014865C;
extern u8  D_80148698;
extern u8  D_80148699;
extern s16 D_801492DA;

extern s16 D_801492DC;

/* D_801FA180 */
extern s32      D_801FA1A4[];
extern s32      D_801FA1C4[];
/* func_801F75BC */
void            Scene_BoxDrawLines(u8 weight, u8 shade);
extern Callback D_801FA1E4[];

extern s8       D_801FA21C[];
extern s8       D_801FA220[];
/* D_801FA224 */
/* D_801FA228 */
extern u8       g_ScenePositions;
/* D_801FA230 */
extern Callback g_ScenePositionDispatch[];

/* The eight 16-byte path points the scene's quad draws from; Scene_BoxFillVertices stamps the box's eight corners into D_801FA240 and Scene_BoxDrawQuad draws them. */
extern ScenePathPoint D_801FA240[];

/* func_801F7CF0 */
void Scene_ParticleDraw(SceneParticle* particle);

void Scene_ModeRun(void);
void Scene_MomoTowerHandOver(void);
void func_801F8160(void);

void Scene_ClearActor_801F7A64(void);
void Scene_PathSpawnParticles(void);
void func_801F77EC(void);
s32  Scene_CheckNever(void);
void Scene_DispatchActor(Actor* entity);
s32  Scene_DispatchByPosition(s32 x, s32 y);
void Scene_RunFrame(void);
s8   Scene_Scenario4TestStepTrigger(s32 x, s32 y);
void func_801F7AC8(void);
void func_801F7B00(void);
void func_801F7BC0(void);
void Scene_Mode1Run(void);
void Scene_Mode2Run(void);
void Scene_ModeIdle(void);

void func_801F6DD4(void);

#endif
