/* Every change must verify every member: func_801EF3B0 (magic137), func_801EF688 (magic067). */
MATCH static void Effect_SetFacingMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    long    flags;

    PushMatrix();
    rot.vx = 0;
    rot.vy = 0;
    switch (SELF(PartyMember)->facing) {
        case 0:
            rot.vz = 0;
            break;
        case 1:
            rot.vz = ANGLE_90;
            break;
        case 2:
            rot.vz = ANGLE_180;
            break;
        case 3:
            rot.vz = ANGLE_270;
            break;
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}
