#include "engine/game/00/game_00.h"

u32 D_80195890 = 0;

/* func_801A44A4 */
/* Steps over a control record without running it. */
/* func_801A44A4 */
MATCH u8* Area_SkipSetupBranch(u8* script) {
    switch (script[0]) {
        case AREA_SETUP_CONTROL_IF:
        case AREA_SETUP_CONTROL_IF_NOT:
            script = Area_SkipSetupIf(script);
            break;
        case AREA_SETUP_CONTROL_IF_CHAIN:
            script = Area_SkipSetupIfChain(script);
            break;
        case AREA_SETUP_CONTROL_SET_SCENARIO_ID_BYTE:
            script++;
            /* fallthrough */
        case AREA_SETUP_CONTROL_SET_SCENARIO_ID:
            script++;
            break;
            PORT(default : return NULL;)
    }
    return script;
}

/* The setup branch skip and the if chain run. */

/* func_801A4518 */
/* Runs the branch of the first holding test of a 0xF4 chain. */
/* func_801A4518 */
MATCH u8* Area_RunSetupIfChain(u8* script) {
    const ScriptOpCallback* handler;
    s8                      flag;
    s32                     lead;
    u8                      op;

    flag = 1;
    lead = (u8)*script++;
    ReturnValueIfOob(lead, AREA_SCRIPT_TEST_COUNT, NULL);
    handler = &g_AreaScriptTests[(s8)lead];
    for (;;) {
        ReturnValueIfNull(script, NULL);
        op = *script;
        if (op == AREA_SETUP_CONTROL_CHAIN_END) {
            goto done;
        }
        PORT(if (op != AREA_SETUP_CONTROL_CHAIN_ELSE_IF && op != AREA_SETUP_CONTROL_CHAIN_ELSE) return NULL;)
        if (op == AREA_SETUP_CONTROL_CHAIN_ELSE_IF) {
            script += 1;
            if (flag != 0) {
                if (PORT_EXPR((*handler)(&script) != 0,
                              handler != NULL && *handler != NULL && (*handler)(&script) != 0)) {
                    flag = 0;
                    script += 1;
                    script = Area_RunSetupChainBody(script);
                } else {
                    script += 1;
                    script = Area_SkipSetupChainBody(script);
                }
            } else {
                script += 1;
                script = Area_SkipSetupChainBody(script);
            }
        }
        ReturnValueIfNull(script, NULL);
        if (*script != AREA_SETUP_CONTROL_CHAIN_ELSE) {
            PORT(if (*script != AREA_SETUP_CONTROL_CHAIN_END && *script != AREA_SETUP_CONTROL_CHAIN_ELSE_IF) script +=
                 1;)
            continue;
        }
        script += 1;
        if (flag != 0) {
            flag   = 0;
            script = Area_RunSetupChainBody(script);
        } else {
            script = Area_SkipSetupChainBody(script);
        }
    }
done:
    script += 1;
    return script;
}
