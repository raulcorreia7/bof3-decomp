/* scena00: dauna mine adult. */
#include "scena00_00.h"
#include "area/map.h"

/* func_801FB204 */
MATCH void Scene_DaunaMineAdultPart1Run(void) {
    u8 slot;

    switch (g_ScenarioState.step) {
        case 0:
            g_ScriptVarsReq.byte = 0xA;
            Scene_SetupParty(1);
            Area_ScrollStartRoute(1);
            g_ScenarioState.step = 1;
            break;

        case 1:
            if (g_ScriptVarsReq.byte == 0xD) {
                func_801BFE34(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 7);
                Game_BattleStartScripted(7);
                g_ScenarioState.step = 2;
            }
            break;

        case 2:
            break;

        case 3:
            g_GameFlags |= 0x180;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA00_014, 4);
            break;

        case 4:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                g_ScriptVarsReq.byte = 0x1E;
                g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FAST_FADE_IN);
                g_PartyPos.x.fixed             = TO_COORD(47);
                g_AreaScrollTargetX            = TO_COORD(47);
                g_PartyPos.y.fixed             = TO_COORD(29);
                g_AreaScrollTargetCoordY.fixed = TO_COORD(29);
                Area_InitMapRenderer();
                g_PartyPos.z.fixed = TO_COORD(1408);
                Area_ScrollAdvance(1408);
                g_AreaCameraAngle.vx     = -778;
                g_AreaCameraAngle.vz     = 384;
                g_AreaCameraOffsetZ      = 0x480;
                g_ScenarioState.timer_06 = 30;
                g_ScenarioState.step     = 5;
            }
            break;

        case 5: {
            u16* countdown;

            if (WINDOW_EFFECT_IDLE()) {
                countdown = &g_ScenarioState.timer_06;
                if (TIMER_EXPIRED(*countdown)) {
                    Area_ScrollStartRoute(2);
                    g_PartyPos.z.fixed = TO_COORD(1408);
                    Area_ScrollAdvance(g_PartyPos.z.part.integer);
                    slot                        = Actor_FindFreeSpawned();
                    g_ScratchPad.cells.bytes[0] = slot;
                    if ((slot & BYTE_MASK) != GAME_NONE) {
                        g_SpawnedActors[slot].header.flags                          = 1;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x20;
                    }
                    *countdown           = 0x20;
                    g_ScenarioState.step = 6;
                }
            }
            break;
        }

        case 6: {
            u16* countdown;

            countdown = &g_ScenarioState.timer_06;
            if (*countdown != 0) {
                (*countdown)--;
                g_AreaCameraOffsetZ -= 0x24;
            } else {
                g_ScenarioState.step = 7;
                g_ScriptVarsReq.byte++;
            }
            break;
        }

        case 7:
            if (g_ScriptVarsReq.byte == 0x24) {
                SND_BGMPlay(4, 0x69, 8);
                g_ScenarioState.step = 8;
            }
            break;

        case 8:
            if (g_ScriptVarsReq.byte == 0x25) {
                Game_RequestAreaChange(AREA_ID_TITLE_INTRO, TO_COORD(4), TO_COORD(36), FACING_UP);
                g_ScenarioState.state_04 = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* func_801FB620 */
MATCH void Scene_DaunaMineAdultPart2Run(void) {
    volatile u8* state;

    state = &g_ScenarioState.step;
    if (*state == 0) {
        SYS_SetFlag(g_SceneFlags, 6);
        Scene_SetupParty(2);
        g_ScenarioState.state_04 = 0;
        *state                   = 0;
    }
}

/* func_801FB67C */
MATCH void Scene_DaunaMineAdultPart3Run(void) {
    u8* state;

    state = &g_ScenarioState.step;
    switch (*state) {
        case 0:
            if (g_ScriptVars[2] == 0x71) {
                g_ScenarioState.timer_06 = 60;
                *state                   = 2;
            }
            break;
        case 2:
            if (g_ScenarioState.timer_06 != 0) {
                g_ScenarioState.timer_06--;
            } else {
                Game_RequestAreaChange(AREA_ID_DAUNA_MINE_ADULT, TO_COORD(15), TO_COORD(33), FACING_UP);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                g_ScriptVarsReq.word     = 0;
                *state                   = 0;
                g_ScenarioState.state_04 = 0xA;
            }
            break;
    }
}

/* Scene angle interpolation: turns the scene angle g_AreaCameraAngle.vz to `degrees`,
 * spreading the turn over `duration` times the route's base frame count;
 * returns nonzero until it completes. */

/* func_801FB744 */
MATCH void Scene_DaunaMineAdultPart4Run(void) {
    u8* state;

    state = &g_ScenarioState.step;
    switch (*state) {
        case 0:
            if (Camera_StepAngle(0x2D, 0xA) == 0) {
                g_ScenarioState.timer_06 = 50;
                *state                   = 1;
            }
            break;

        case 1: {
            u8* request;

            request = &g_ScriptVars[2];
            if (*request & 0x1) {
                g_PartyActors[3].pos.x.fixed = ((RANDOM_MASK(7) - 3) << 0xA) + (TO_COORD(26) + COORD_HALF);
                g_PartyActors[3].pos.y.fixed = ((RANDOM_MASK(7) - 3) << 0xA) + (TO_COORD(21) + COORD_HALF);
            }
            if (*request == 3) {
                if (g_ScenarioState.timer_06 != 0) {
                    g_ScenarioState.timer_06--;
                } else {
                    Game_RequestAreaChange(AREA_ID_DAUNA_MINE_ADULT, TO_COORD(26), TO_COORD(22), FACING_UP);
                    *state = 2;
                }
            }
            break;
        }

        case 2:
            if (Camera_StepAngle(0xF, 0xA) == 0) {
                *state          = 3;
                g_ScriptVars[2] = 4;
            }
            break;

        case 3:
            if (g_ScriptVars[2] == 9) {
                g_GameFlags &= 0xFF7F;
                Game_RequestAreaChange(AREA_ID_NO_TEXT_25, TO_COORD(11) + COORD_HALF, TO_COORD(90), FACING_UP);
                g_ScenarioState.state_04 = 0xB;
                g_ScenarioState.timer_06 = 600;
                *state                   = 0;
            }
            break;
    }
}
