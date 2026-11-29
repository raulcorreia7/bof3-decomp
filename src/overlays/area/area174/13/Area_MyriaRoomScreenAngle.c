#include "area174_13.h"

/* func_801F3320 */
MATCH u16 Area_MyriaRoomScreenAngle(s32* from, s32* to) {
    DVECTOR start;
    DVECTOR end;

    Camera_ProjectPoint(from, &start);
    Camera_ProjectPoint(to, &end);
    return ratan2(end.vy - start.vy, end.vx - start.vx);
}
