#include "scena04_00.h"

/* D_801FA224 */
SceneActorCallback         g_SceneActorDispatch[1] ALIGNED(4)    = {(SceneActorCallback)(void (*)(void))Scene_MarkTowerIntro};
/* D_801FA228 */
u8                         g_ScenePositions[8] ALIGNED(4)        = {0x30, 0x83, 0x06, 0x05, 0x02, 0x00, 0x00, 0x00};
/* D_801FA230 */
Callback                   g_ScenePositionDispatch[4] ALIGNED(4) = {(Callback)Scene_BeginRocketLaunch, (Callback)Party_ResetToRyuNinaYoung, (Callback)Scene_SetPartyRyuYoungNinaYoungMomo,
                                                                    (Callback)Scene_ModeIdle_801FA178};
/* D_801FA240 */
ScenePathPoint             g_SceneLaserCorners[8] ALIGNED(4)     = {{0}};
/* D_801FA2C0 */
s32                        g_SceneLaserRays[1] ALIGNED(4)        = {0};
/* D_801FA2C4 */
s32 g_SceneRayFirstStartY  ALIGNED(4)                            = 0;
/* D_801FA2C8 */
s32 g_SceneRayFirstStartZ  ALIGNED(4)                            = 0;
static u8                  s_gap_801FA2CC[4]                     = {0x00, 0x00, 0x00, 0x00};
/* D_801FA2D0 */
s32 g_SceneRayFirstEndX    ALIGNED(4)                            = 0;
/* D_801FA2D4 */
s32 g_SceneRayFirstEndY    ALIGNED(4)                            = 0;
/* D_801FA2D8 */
s32 g_SceneRayFirstEndZ    ALIGNED(4)                            = 0;
static u8                  s_gap_801FA2DC[8]                     = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FA2E4 */
s32 g_SceneRaySecondStartY ALIGNED(4)                            = 0;
/* D_801FA2E8 */
s32 g_SceneRaySecondStartZ ALIGNED(4)                            = 0;
static u8                  s_gap_801FA2EC[4]                     = {0x00, 0x00, 0x00, 0x00};
/* D_801FA2F0 */
s32 g_SceneRaySecondEndX   ALIGNED(4)                            = 0;
/* D_801FA2F4 */
s32 g_SceneRaySecondEndY   ALIGNED(4)                            = 0;
/* D_801FA2F8 */
s32 g_SceneRaySecondEndZ   ALIGNED(4)                            = 0;
static u8                  s_gap_801FA2FC[8]                     = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FA304 */
s32 g_SceneRayThirdStartY  ALIGNED(4)                            = 0;
/* D_801FA308 */
s32 g_SceneRayThirdStartZ  ALIGNED(4)                            = 0;
static u8                  s_gap_801FA30C[4]                     = {0x00, 0x00, 0x00, 0x00};
/* D_801FA310 */
s32 g_SceneRayThirdEndX    ALIGNED(4)                            = 0;
/* D_801FA314 */
s32 g_SceneRayThirdEndY    ALIGNED(4)                            = 0;
/* D_801FA318 */
s32 g_SceneRayThirdEndZ    ALIGNED(4)                            = 0;
static u8                  s_gap_801FA31C[8]                     = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FA324 */
s32 g_SceneRayFourthStartY ALIGNED(4)                            = 0;
/* D_801FA328 */
s32 g_SceneRayFourthStartZ ALIGNED(4)                            = 0;
static u8                  s_gap_801FA32C[4]                     = {0x00, 0x00, 0x00, 0x00};
/* D_801FA330 */
s32 g_SceneRayFourthEndX   ALIGNED(4)                            = 0;
/* D_801FA334 */
s32 g_SceneRayFourthEndY   ALIGNED(4)                            = 0;
/* D_801FA338 */
s32 g_SceneRayFourthEndZ   ALIGNED(4)                            = 0;
static u8                  s_gap_801FA33C[8]                     = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FA344 */
s32 g_SceneRayFifthStartY  ALIGNED(4)                            = 0;
/* D_801FA348 */
s32 g_SceneRayFifthStartZ  ALIGNED(4)                            = 0;
static u8                  s_gap_801FA34C[4]                     = {0x00, 0x00, 0x00, 0x00};
/* D_801FA350 */
s32 g_SceneRayFifthEndX    ALIGNED(4)                            = 0;
/* D_801FA354 */
s32 g_SceneRayFifthEndY    ALIGNED(4)                            = 0;
/* D_801FA358 */
s32 g_SceneRayFifthEndZ    ALIGNED(4)                            = 0;
static u8                  s_gap_801FA35C[4]                     = {0x00, 0x00, 0x00, 0x00};
