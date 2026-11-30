#include "engine/game/00/game_00.h"

/* func_801A96E4 */
/* Runs one sound opcode. */
MATCH void Script_OpsRunSound(ScriptState* state, ScriptStream base) {
    switch (*(base + state->cursor)) {
        case ACTOR_SCRIPT_SOUND_PLAY_SE:
            SND_SEPlay(*(base + state->cursor + 1));
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_1:
            SND_SEPlay(*(base + state->cursor + 1) | 0x100);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_2:
            SND_SEPlay(*(base + state->cursor + 1) | 0x200);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_3:
            SND_SEPlay(*(base + state->cursor + 1) | 0x300);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_BGM:
            SND_BGMPlay(*(base + state->cursor + 1), 0x64, 8);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_FADE_OUT_BGM:
            SND_BGMFadeOut(*(base + state->cursor + 1), 0x64, 8);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SEQUENCE:
            SND_SeqPlay(*(base + state->cursor + 1), *(base + state->cursor + 2), *(base + state->cursor + 3), *(base + state->cursor + 3));
            state->cursor += 3;
            break;
        case ACTOR_SCRIPT_SOUND_STOP_SEQUENCE:
            SND_SeqStop(*(base + state->cursor + 1), *(base + state->cursor + 2));
            state->cursor += 2;
            break;
        case ACTOR_SCRIPT_SOUND_FADE_IN_SEQUENCE:
            SND_SeqFadeIn(*(base + state->cursor + 1), *(base + state->cursor + 2), *(base + state->cursor + 3), *(base + state->cursor + 4));
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_SOUND_START_DECRESCENDO:
            SND_StartDecrescendo(*(base + state->cursor + 1), *(base + state->cursor + 2), *(base + state->cursor + 3), *(base + state->cursor + 4));
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_SOUND_QUEUE_SE_VOLUME:
            SND_SEQueueVolume(*(base + state->cursor + 2) | (*(base + state->cursor + 1) << 8), *(base + state->cursor + 3), *(base + state->cursor + 4));
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_CUE:
            Actor_PlayCueByDistance(*(base + state->cursor + 2) | (*(base + state->cursor + 1) << 8), *(base + state->cursor + 3));
            state->cursor += 3;
            break;
        case ACTOR_SCRIPT_SOUND_START_BGM:
            SND_BGMStart(*(base + state->cursor + 1), 0x64, 8);
            state->cursor += 1;
            break;
        default:
            break;
    }
}
