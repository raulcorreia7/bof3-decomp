#ifndef OVERLAY_ACTOR_SCRIPT_H
#define OVERLAY_ACTOR_SCRIPT_H

#include "types.h"

/* The high nibble of an actor script opcode selects its handler group. */
typedef enum ActorScriptGroup {
    ACTOR_SCRIPT_GROUP_FLOW            = 0x00, /* jumps, branches, calls: Script_OpsUpdateFlow */
    ACTOR_SCRIPT_GROUP_WALK_FACING_0_1 = 0x10, /* 0x10 to 0x4F: step toward a facing (bits 3-5) for a count (bits 0-2) */
    ACTOR_SCRIPT_GROUP_WALK_FACING_2_3 = 0x20,
    ACTOR_SCRIPT_GROUP_WALK_FACING_4_5 = 0x30,
    ACTOR_SCRIPT_GROUP_WALK_FACING_6_7 = 0x40,
    ACTOR_SCRIPT_GROUP_SET_ROUTE_WAIT  = 0x50, /* store the low nibble as the wait the route takes on arrival */
    ACTOR_SCRIPT_GROUP_FACE            = 0x60, /* Script_OpsRunFace */
    ACTOR_SCRIPT_GROUP_STAGE           = 0x80, /* Script_OpsRunStage */
    ACTOR_SCRIPT_GROUP_SPAWN           = 0x90, /* Script_OpsRunSpawn */
    ACTOR_SCRIPT_GROUP_VAR             = 0xA0, /* script variable ops, run by Script_OpsUpdateFlow; a failed one holds the cursor here */
    ACTOR_SCRIPT_GROUP_SOUND           = 0xB0, /* Script_OpsRunSound, run by Script_OpsUpdateFlow */
    ACTOR_SCRIPT_GROUP_APPEARANCE      = 0xC0, /* Script_OpsRunAppearance */
    ACTOR_SCRIPT_GROUP_WAIT            = 0xD0, /* Script_OpsRunWait */
    ACTOR_SCRIPT_GROUP_CONTROL         = 0xE0, /* Script_OpsRunControl */
    ACTOR_SCRIPT_GROUP_MOTION          = 0xF0, /* Script_OpsRunMotion */
} ActorScriptGroup;

/* A handler returns this facing when the script keeps the actor's own. */
#define ACTOR_SCRIPT_NO_FACING       0xFF
#define ACTOR_SCRIPT_GROUP_MASK      0xF0

/* A cursor or jump target with this bit set names a label id; Script_FindLabel turns it into an offset. */
#define ACTOR_SCRIPT_LABEL_FLAG      0x4000
#define ACTOR_SCRIPT_TARGET_HI_MASK  0xC0
#define ACTOR_SCRIPT_TARGET_HI_LABEL 0x40

/* The executable's actor functions, in address order. */
/* func_8014D54C */
void        Script_CopyRecord(u32 record_index, u8* staging, u32 size);
/* func_8014D5F0 */
void        Script_Switch(u8 value, u8* dest, s32 size);
/* func_8014D664 */
void        Script_Stage(s32 script_index, s32 position, u8* staging, s32 size);
/* func_8014D6B8 */
void        Script_Select(u8 script_index);
/* func_8014D6DC */
void        Script_Begin(s32 script_index, s32 position);
/* func_8014D8D4 */
u32         Script_Request(u8 script_index);
/* func_8014D910 */
void        Script_Seek(u16 position);
/* func_8014D978 */
u8          Script_AnimStepLoop(void);
/* func_8014DAEC */
u8          Script_AnimStepOnce(void);
/* func_8015B4F4 */
s8          Script_FindSlot(s32 code);
/* func_8015BAC4 */
extern void Script_DispatchSelector(u8 selector);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_ACTOR_SCRIPT_H_LOCAL)
#define OVERLAY_ACTOR_SCRIPT_H_LOCAL
/* func_8014DB98 */
extern void Script_AnimStageStep(void);

/* func_8015B870 */
s32 Script_ReadValue(u32 type);
/* func_801A8D38 */
u8  Script_Run(ScriptState* sub, ScriptStream target);
/* func_801AC8F0 */
u16 Script_FindLabel(ScriptState* state, u8 wanted_id, ScriptStream base);

#endif
