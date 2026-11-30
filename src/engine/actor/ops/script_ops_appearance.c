#include "engine/game/00/game_00.h"

#define CUR(s)       FIELD(u16, (s), 0xAu)
#define PACK24(c, o) (((s32)(s8)(c)[o] << 0x10) | ((c)[(o) + 1] << 8))

/* func_801AAB00 */
/* Runs one appearance opcode. */
#ifdef NON_MATCHING
NON_MATCHING u8 Script_OpsRunAppearance(ScriptState* sub, ScriptStream stream, u8 value) {
    u8* code;
    u8* cmd;
    u8  slot;
    s32 cur;
    s8  turn_delta;
    u16 next;
    u8  goal;
    u16 step;
    u8  turn_arg;

    code = stream;
    switch (code[CUR(sub)]) {
        case ACTOR_SCRIPT_APPEARANCE_START_PALETTE_FADE:
            if (Actor_GetOwner() != 1) {
                g_CurrentActor->fade_slot = GFX_PaletteAllocFade(SELF(void), (code + CUR(sub))[1], (code + CUR(sub))[2], (code + CUR(sub))[3], (code + CUR(sub))[4]);
            } else {
                g_Game.current->palette_fade = GFX_PaletteAllocFade(SELF(void), (code + CUR(sub))[1], (code + CUR(sub))[2], (code + CUR(sub))[3], (code + CUR(sub))[4]);
            }
            CUR(sub) += 4;
            break;
        default:
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_PALETTE_FADE:
            if (Actor_GetOwner() != 1) {
                g_PaletteFades[g_CurrentActor->fade_slot].offset.r += (code + CUR(sub))[1];
                g_PaletteFades[g_CurrentActor->fade_slot].offset.g += (code + CUR(sub))[2];
                g_PaletteFades[g_CurrentActor->fade_slot].offset.b += (code + CUR(sub))[3];
            } else {
                g_PaletteFades[g_Game.current->palette_fade].offset.r += (code + CUR(sub))[1];
                g_PaletteFades[g_Game.current->palette_fade].offset.g += (code + CUR(sub))[2];
                g_PaletteFades[g_Game.current->palette_fade].offset.b += (code + CUR(sub))[3];
            }
            CUR(sub) += 3;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SUB_PALETTE_FADE:
            if (Actor_GetOwner() != 1) {
                g_PaletteFades[g_CurrentActor->fade_slot].offset.r -= (code + CUR(sub))[1];
                g_PaletteFades[g_CurrentActor->fade_slot].offset.g -= (code + CUR(sub))[2];
                g_PaletteFades[g_CurrentActor->fade_slot].offset.b -= (code + CUR(sub))[3];
            } else {
                g_PaletteFades[g_Game.current->palette_fade].offset.r -= (code + CUR(sub))[1];
                g_PaletteFades[g_Game.current->palette_fade].offset.g -= (code + CUR(sub))[2];
                g_PaletteFades[g_Game.current->palette_fade].offset.b -= (code + CUR(sub))[3];
            }
            CUR(sub) += 3;
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_SCALE:
            SELF(Actor)->scale_flag = (code + CUR(sub))[1];
            SELF(Actor)->scale.x += PACK24(code + CUR(sub), 2);
            SELF(Actor)->scale.y += PACK24(code + CUR(sub), 4);
            CUR(sub) += 5;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SUB_SCALE:
            SELF(Actor)->scale_flag = (code + CUR(sub))[1];
            SELF(Actor)->scale.x -= PACK24(code + CUR(sub), 2);
            SELF(Actor)->scale.y -= PACK24(code + CUR(sub), 4);
            CUR(sub) += 5;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SET_TRANSPARENCY:
            if ((code + CUR(sub))[1] & 0x80) {
                *SELF(u8) |= ACTOR_FLAG_SEMI_TRANSPARENT;
            } else {
                *SELF(u8) &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
            }
            SELF(Actor)->tint.steps.flags = (code + CUR(sub))[1] & 3;
            CUR(sub) += 1;
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_TINT:
            SELF(Actor)->tint.bytes.rgb.r += (code + CUR(sub))[1];
            SELF(Actor)->tint.bytes.rgb.g += (code + CUR(sub))[2];
            SELF(Actor)->tint.bytes.rgb.b += (code + CUR(sub))[3];
            CUR(sub) += 3;
            break;
        case ACTOR_SCRIPT_APPEARANCE_ADD_SCALE_AND_MOVE:
            SELF(Actor)->scale_flag = 2;
            SELF(Actor)->scale.x += PACK24(code + CUR(sub), 1);
            SELF(Actor)->scale.y += PACK24(code + CUR(sub), 3);
            SELF(Actor)->pos.x.fixed += PACK24(code + CUR(sub), 5);
            SELF(Actor)->pos.y.fixed += PACK24(code + CUR(sub), 7);
            SELF(Actor)->pos.z.fixed += PACK24(code + CUR(sub), 9);
            CUR(sub) += 0xA;
            break;
        case ACTOR_SCRIPT_APPEARANCE_TURN_TO:
            cmd  = code + CUR(sub);
            slot = SELF(Actor)->direction;
            if (slot == cmd[1]) {
                CUR(sub) += 2;
            } else {
                turn_arg = cmd[2];
                if (turn_arg & 0x80) {
                    SELF(Actor)->direction = (slot + 1) & 7;
                } else {
                    SELF(Actor)->direction = (slot - 1) & 7;
                }
                if (Actor_GetOwner() != 1) {
                    Script_DispatchSelector(SELF(Actor)->direction);
                } else {
                    Script_Select(SELF(Actor)->direction);
                }
                FIELD(s8, sub, 0x1u) = turn_arg & 0xF;
                CUR(sub) -= 1;
            }
            value = SELF(Actor)->direction;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SET_UNK_2B:
            SELF(Actor)->rotation = (code + CUR(sub))[1];
            CUR(sub) += 1;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SET_UNK_94:
            g_CurrentActor->action_index = (code + CUR(sub))[1];
            CUR(sub) += 1;
            break;
        case ACTOR_SCRIPT_APPEARANCE_SELECT_SCENE_SCRIPT: {
            const u8* scene = code + CUR(sub);
            Area_SceneSelectRecord(scene[2] | (scene[1] << 8));
        }
            Script_Select((code + CUR(sub))[3]);
            SELF(Actor)->mirror = (code + CUR(sub))[4] & 1;
            CUR(sub) += 4;
            break;
        case ACTOR_SCRIPT_APPEARANCE_WAIT_UNTIL_MOVE_ENDS:
            if ((*(u16*)sub & 0x30) == 0x10) {
                CUR(sub) -= 1;
            }
            break;
        case ACTOR_SCRIPT_APPEARANCE_FREE_PALETTE_FADE:
            GFX_PaletteFreeFadeTarget(SELF(void));
            break;
        case ACTOR_SCRIPT_APPEARANCE_TURN_TO_PARTY:
            cur  = SELF(Actor)->direction & 7;
            goal = g_Game.members[0].facing ^ 4;
            step = cur;
            if (step != goal) {
                s32 direction;
                turn_delta = goal - cur;
                direction  = step + 1;
                if (turn_delta <= 0) {
                    direction = step - 1;
                }
                SELF(Actor)->direction = direction & 7;
                if (Actor_GetOwner() != 1) {
                    Script_DispatchSelector(SELF(Actor)->direction);
                } else {
                    Script_Select(SELF(Actor)->direction);
                }
                FIELD(s8, sub, 0x1u) = 2;
                CUR(sub) -= 1;
            }
            value = SELF(Actor)->direction;
            break;
    }
    return value;
}
#else
INCLUDE_ASM(Script_OpsRunAppearance);
#endif
