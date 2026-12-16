/* Runs the area script row under the script cursor when the row's step byte differs from the actor's
 * facing: turns the actor to the given direction, calls that step's handler and rewinds the cursor; otherwise
 * it skips the row. The member declares `AreaLoad* bank`, `u8* table` and `u8* row`.
 * Members: area174/13 func_801F4810 and func_801F48EC. */
#define ACTOR_RUN_SCRIPT_ROW_STEP(NEXT_DIRECTION)

#define AREA174_MYRIA_ROOM_PARTICLE_MODE_HANDLERS_COUNT  4
#define AREA174_MYRIA_ROOM_CELL_LIFT_STEP_HANDLERS_COUNT 5
#define AREA174_MYRIA_ROOM_CELL_LIFT_PARAMS_BYTES        20
#define AREA174_MYRIA_ROOM_SCREEN_SCALES_BYTES           4
#define AREA174_MYRIA_ROOM_PALETTE_FRAMES_COUNT          17
#define AREA174_MYRIA_ROOM_POSE_SCRIPTS_COUNT            3
#define AREA174_MYRIA_ROOM_SHAKE_OFFSETS_BYTES           16
#define AREA174_PAD_00_BYTES                             3
#define AREA174_PAD_18_BYTES                             4
#define AREA174_PAD_28_BYTES                             4
bank  = g_AreaLoads[g_GameAreaId];
table = bank->scripts;
row   = ((u8**)table)[g_ScriptState->script_index];
if (SELF(Actor)->direction != row[g_ScriptState->cursor + 2]) {
    SELF(Actor)->direction = (NEXT_DIRECTION) & 7;
    Area_MyriaRoomSetPose(g_AreaMyriaRoomPoseScripts[*(row + (u32)(g_ScriptState->cursor + 3))],
                          SELF(Actor)->direction);
    g_ScriptState->cursor -= 2;
} else {
    g_ScriptState->cursor += 2;
}
