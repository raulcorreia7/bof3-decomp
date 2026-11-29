#include "area174_13.h"

/* func_801F4A5C */
MATCH void Area_MyriaRoomSetPose(u8* pairs, s32 facing) {
    u8 offset;

    offset                 = facing * 2;
    SELF(Actor)->direction = facing;
    Script_Select(pairs[offset]);
    SELF(Actor)->mirror = pairs[offset + 1];
}
