#ifndef OVERLAY_WORLD00_AREA008_13_H
#define OVERLAY_WORLD00_AREA008_13_H
#include "overlays/area/worlds/world00.h"
#include <rand.h>
#include <stdio.h>

#define WORLD00_AREA008_SCRATCH_PTR SP_REF(volatile Actor*, 0x44u)
#define WORLD00_AREA008_STATE_PTR   (*(volatile Actor**)&g_Game.current)
#define g_CurrentActor              (*(s32*)&g_CurrentActor)

/* The world overlay's reading of the shared field work row. */

extern volatile u8 D_801460E8;
extern u16         D_80146876[];
extern char        D_801F2C14[3];
extern u8          D_801F4674[12];
extern u8          D_801F4680[8];
extern Callback    D_801F46B0[15];
/* D_801F46EC */
extern Callback    g_AreaMode2Routines[3];
extern u8          D_801F46F8[3320];
/* D_801F53F0 */
extern u16         g_AreaAnswerScriptMessages[2];
extern volatile u8 D_801F53F4;
extern u8          D_801F53F5;
extern u8          D_801F53F6;
extern u8          D_801F53F7;
extern char        WORLD00_AREA008_D_801F2C04[];
extern char        WORLD00_AREA008_D_801F2C10[];
extern Callback    g_AreaModeRoutines[10];

/* func_801F2C5C */
void Area_TrialStart(void);
/* func_801F2C88 */
void Area_TrialBegin(void);
/* func_801F2D24 */
void Area_TrialWaitPose4(void);
/* func_801F2E1C */
void Area_TrialCountdown(void);
/* func_801F39BC */
void Area_TargetEnd(void);
/* func_801F2F24 */
void Area_DrawSelectMode(void);
/* func_801F2F78 */
void Area_TrialCooldown(void);
/* func_801F3010 */
void Area_TrialHit(void);
/* func_801F30B8 */
void Area_TrialWaitPose8(void);
/* func_801F317C */
void Area_DrawSelectMode_801F317C(void);
/* func_801F31D0 */
void Area_TrialEnd(void);
/* func_801F3288 */
void Area_TargetStart(void);
/* func_801F32AC */
void Area_TargetArm(void);
/* func_801F3344 */
void Area_TargetCue(void);
/* func_801F33F0 */
void Area_TargetStrike(void);
/* func_801F34FC */
void Area_TargetWaitPose2(void);
/* func_801F357C */
void Area_TargetRearm(void);
/* func_801F3654 */
void Area_DoNothing(void);
/* func_801F365C */
void Area_TargetWaitPose8(void);
void func_801F36DC(void);
/* func_801F37B4 */
void Area_DoNothing_801F37B4(void);
/* func_801F37BC */
void Area_TargetRecoil(void);
/* func_801F39B4 */
void Area_DoNothing_801F39B4(void);
/* func_801F3AA8 */
void Area_TimerStart(void);
/* func_801F3AE8 */
void Area_TimerTick(void);
void func_801F3BB4(void);
/* func_801F3C2C */
void Area_TimerDrawTime(void);
/* func_801F3D18 */
void Area_TimerDrawCount(void);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
/* func_801F42D4 */
void Area_AnswerPickMessageScript(void);
/* func_801F4334 */
void Area_SetCellCodes(void);
/* func_801F437C */
void Area_ShowMasterTestFailed(void);
/* func_801F43C8 */
void Area_ShowMasterTestPassed(void);
void func_801F4424(void);
/* func_801F450C */
void Area_AddCameraOffsetX20(void);
void Area_ResetCameraOffsetY(void);
/* func_801F4600 */
void Area_Actor6StepLeft(void);
/* func_801F461C */
void Area_ClearCellCodes(void);

/* Select the work mode from the area flag bytes: mode 9 when bit 7 is set,
 * else mode 5 when the second byte is 3. */
static inline void FieldSelectDrawMode(void) {
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }
    if (g_ScriptVars[2] == 3) {
        SELF(Actor)->header.mode = 5;
    }
}

/* Clear the mode guard, mark the slot live, point the work pointer at the
 * indexed row and hand control to the area script. */
static inline void FieldActivateActor(void) {
    Actor* s;
    Actor* e;
    s32    index;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 0x0E;
        return;
    }
    s = &g_Actors[SELF(Actor)->param.unk_0B];
    s->header.flags |= 0x40;
    s               = SELF(Actor);
    index           = s->param.unk_0B;
    g_ScriptVars[2] = 3;
    e               = &g_Actors[index];
    g_Self          = e;
    Script_Select(1);
    s->header.mode = 1;
    g_Self         = s;
}

#endif
