#include "area174_13.h"

/* func_801F4AB4 */
MATCH void Area_MyriaRoomRunFade(void) {
    Callback table[2] = {Area_MyriaRoomFadeTintUp, func_801F4C68};

    table[SELF(Actor)->unk_04]();
}
