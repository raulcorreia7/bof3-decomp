/* Reads the script table row for the loaded area at the script row and
 * cursor, starts that step's actor script at the saved program counter
 * and stores the row argument.
 */
/* func_801F4100, func_801F2E5C */
MATCH static void Area_ActorBeginScript(void) {
    AreaLoad* bank;
    u8**      table;
    u8*       row;
    u8        step;
    u8        arg;

    bank  = g_AreaLoads[g_GameAreaId];
    table = bank->scripts;
    row   = table[g_ScriptState->script_index];
    row += g_ScriptState->cursor;
    step = row[2];
    arg  = row[3];
    Script_Begin(step, (u16)(SELF(Actor)->script_pc - 2));
    SELF(Actor)->mirror = arg;
    g_ScriptState->cursor += 2;
}

/* Starts the area script step at the cursor once the task script_pc is 2;
 * otherwise rewinds the cursor to repeat the command.
 */
/* func_801F41A8, func_801F2F04 */
MATCH static void Area_ActorBeginScriptAtStart(void) {
    AreaLoad* bank;
    u8**      table;
    u8*       row;
    u16       pc;
    u8        step;
    u8        arg;

    pc = SELF(Actor)->script_pc;
    if (pc == 2) {
        bank  = g_AreaLoads[g_GameAreaId];
        table = bank->scripts;
        row   = table[g_ScriptState->script_index];
        row += g_ScriptState->cursor;
        step = row[2];
        arg  = row[3];
        Script_Begin(step, (u16)(pc - 2));
        SELF(Actor)->mirror = arg;
        g_ScriptState->cursor += 2;
    } else {
        g_ScriptState->cursor -= 2;
    }
}
