#ifndef SCENARIO_FAMILY_H
#define SCENARIO_FAMILY_H

#include "game.h"
#include "audio/bgm.h"
#include "sys/scratchpad.h"
#include "sys/scene.h"
#include "gfx/prim.h"
#include "area/map.h"
#include "area/effects.h"
#include "sys/actor.h"
#include "scenario/effect.h"
#include "sys/emi.h"
#include "scenario/runtime.h"
#include "sys/cd.h"
#include <memory.h>
#include <stdio.h>
#include <strings.h>

extern const BGMTrack g_BGMTracks[BGM_TRACK_COUNT];

/* sig-kept: the retail callers narrow x and y to u16; the callee masks them to u8. */
s8 func_801A7AD8(u8* entry, u8 count, u16 x, u16 y);

/* The body of a scene's position probe. */
#define SCENE_PROBE_POSITION(table, count, handlers)    \
    do {                                                \
        s8 index;                                       \
                                                        \
        index = func_801A7AD8(&(table), (count), x, y); \
        if (index < 0) {                                \
            return -1;                                  \
        }                                               \
        return (handlers)[index]();                     \
    } while (0)

/* Hand a scene over to the actor routine of `scene`: enter mode 4 with the given state and clear the actor's word at +0x7E. */
#define SCENE_START_ACTOR(actor, scene, step) \
    Scene_SetupParty(scene);                  \
    (actor)->header.mode = 4;                 \
    (actor)->unk_78      = 2;                 \
    (actor)->unk_77      = (step);            \
    (actor)->unk_7E      = 0

/* The red-gradient fade step of the sce15ef images. */
#define SCENE_RED_GRADIENT_FADE(timer, peak, shift)              \
    (timer) = SELF(Actor)->timer;                                \
    if ((timer) == (peak)) {                                     \
        Scene_DrawRedGradient(0xFF);                             \
    } else {                                                     \
        Scene_DrawRedGradient(((timer) << (shift)) & BYTE_MASK); \
    }                                                            \
    if (--SELF(Actor)->timer == 0) {                             \
        func_80196070();                                         \
    }

#define SCRATCH_COLUMN_COUNT  0x80
#define SCRATCH_COLUMN_OFFSET 0
#define SCRATCH_COLUMN_STRIDE 0x14
#define SCAN_BAR_COUNT        16

typedef struct ScanBar {
    /* 0x00 */ u8  in_use;
    /* 0x01 */ u8  unk_01;
    /* 0x02 */ u8  state;
    /* 0x03 */ u8  half_height;
    /* 0x04 */ s16 y;
} ScanBar;

ASSERT_OFFSET(ScanBar, in_use, 0x00);
ASSERT_OFFSET(ScanBar, state, 0x02);
ASSERT_OFFSET(ScanBar, half_height, 0x03);
ASSERT_OFFSET(ScanBar, y, 0x04);
ASSERT_SIZE(ScanBar, 6);

/* The scene context record the entity dispatchers pass to their handler. */

/* Advance the current actor's step byte. */
static inline void Scene_AdvanceActorStep(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->header.step = (u8)(actor->header.step + 1);
}

/* Advance the current actor's mode byte. */
static inline void Scene_AdvanceActorMode(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->header.mode = (u8)(actor->header.mode + 1);
}

/* Clear the scenario variables and the scene's step pair, so the scene restarts at its first step. */
static inline void Scene_ClearScriptState(u8* step) {
    g_ScriptVars[1]      = 0;
    g_ScriptVars[2]      = 0;
    g_ScriptVars[3]      = 0;
    *step                = 0;
    g_ScenarioState.step = 0;
}

/* The scenario request cell: the step machine stores and steps it as a byte, while the frontend reset clears the whole word. */
typedef union SceneRequest {
    u32 word;
    u8  byte;
} SceneRequest;

ASSERT_OFFSET(SceneRequest, word, 0x00);
ASSERT_OFFSET(SceneRequest, byte, 0x00);
ASSERT_SIZE(SceneRequest, 4);

#define g_ScriptVarsReq (*(SceneRequest*)&g_ScriptVars)

s16  func_801F326C(u8 message);
s16  func_801F37AC(s32 message);
void func_801F74EC(void);
void func_801F7A18(void);
void Area_ClearWorkColumn(void);

/* Scene dispatch table indexed by the mode byte at D_80146872. */
extern s8     D_80146872;
/* Prototypes the images of this group share. */
void          func_801D16DC(void);
void          func_801F7180();
void          func_801F78CC();
FallingSpark* func_801F8394(void);
void          func_801F845C();
void          func_801F8530();
void          func_801F9BD4();
void          func_801FC810();
s32           func_801FC8F4(void);

/* The dispatch tables the scenario step code indexes. */
extern SceneActorCallback g_SceneActorDispatch[];
extern Callback           g_SceneEntityDispatch[];
extern Callback           g_SceneActorModeHandlers[];
extern Callback           g_SceneActorStepHandlers[];
extern Callback           g_SceneFrameHandlers[];
extern Callback           g_SceneStateHandlers[];

void Game_ScenarioDispatch(s32 handler_index);

void Area_DrawSpawnSlot(AreaSpawnSlot* slot);

void Game_BattleStartEncounter(s32 origin_x, s32 origin_y, s32 scroll_mode);

s32 Camera_TurnX(s16 target_degrees, s8 step_degrees);

s32 Camera_TurnZ(s16 target_degrees, s8 step_degrees);

void UI_WindowDrawPanelBox(s16 x, s16 y, u8 w, u8 h);

void Party_FlashDamage(s32 color_index);

#endif
