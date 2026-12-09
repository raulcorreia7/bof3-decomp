/* Sets the actor matrix like Effect_SetActorMatrix, rolled a quarter turn when the effect flag is set. */
/* func_801EFA18 (magic107), func_801F1408 (magic151) */
MATCH void Effect_SetActorMatrixQuarterRoll(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 0, 0, 0);
    if (SELF(PartyMember)->facing & 1) {
        rot.vz = ANGLE_90;
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}
