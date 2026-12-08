#include "game_01.h"

/* Runs before the main GAME.EMI entry-1 state handler each frame and redirects
 * early start-button transitions into either state 2 or state 7. */
/* func_801D104C */
MATCH void Title_UpdateStartButton(void) {
    /* The original keeps &g_UITitleInputGate in s0 and reaches the nearby
     * front-state fields as negative byte offsets off that single base, not as
     * standalone globals:
     *   D_80143B40       (0x80143B40) = lhu -0xF3(s0)
     *   g_UITitleState (0x80143C10) = lhu/sh -0x23(s0)
     *   g_UITitleTimer (0x80143C20) = sh -0x13(s0)
     * g_UIWindowEffectBusy, INPUT_State and g_UIPopupRequest are genuine standalone globals (each
     * its own `lui`) and stay declared as such. */
    u8*  front_gate = &g_UITitleInputGate;
    u16* busy =
        (u16*)(front_gate - (sizeof(Thread) + DECOMP_OFFSETOF(Thread, tail.title_screen.popup.bytes.input_gate) -
                             DECOMP_OFFSETOF(Thread, state)));
    u16* state = (u16*)(front_gate - (DECOMP_OFFSETOF(Thread, tail.title_screen.popup.bytes.input_gate) -
                                      DECOMP_OFFSETOF(Thread, tail.title_screen.state)));
    u16* timer = (u16*)(front_gate - (DECOMP_OFFSETOF(Thread, tail.title_screen.popup.bytes.input_gate) -
                                      DECOMP_OFFSETOF(Thread, tail.title_screen.timer)));

    /* FAKE: block boundary after the base setup keeps the field addresses off the gate base. */
    FAKE_ORDER_FENCE();
    if (*front_gate != 0u) {
        if ((g_PadStates[0].pressed & INPUT_START) != 0u) {
            if (EMI_IsReady()) {
                if (WINDOW_EFFECT_IDLE()) {
                    if (*busy == 0u) {
                        if (*state < 3u) {
                            *timer = 1u;
                            *state = 2u;
                        } else if ((g_SysThreads[1].tail.title_screen.popup.request & WIN_POPUP_PENDING_MASK) ==
                                   WIN_POPUP_PENDING_OPEN) {
                            UI_ModeSet(UI_MODE_FADE_OUT);
                            Title_StartSelectionEffect();
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
                            *front_gate = 0u;
                            *state      = 7u;
                        }
                    }
                }
            }
        }
    }
}
