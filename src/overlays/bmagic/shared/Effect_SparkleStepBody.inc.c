BMAGIC_SPARKLE_HANDLERS_T handlers;
u8                        radius;

handlers = BMAGIC_SPARKLE_HANDLERS;
handlers.steps[BMAGIC_SPARKLE_WORK->header.step]();
if ((BMAGIC_SPARKLE_WORK->header.flags & BMAGIC_SPARKLE_IN_USE) && BMAGIC_SPARKLE_WORK->header.step != 0) {
    Effect_SparkleDrawDisc();
    if (BMAGIC_SPARKLE_WORK->phase_0C & 3) {
        Effect_SparkleDrawRays(g_FrameCount >> 1, BMAGIC_SPARKLE_WORK->unk_06);
        radius = BMAGIC_SPARKLE_WORK->unk_06;
        Effect_SparkleDrawWedges((g_FrameCount >> 1) + 4, radius + (radius >> 1));
    }
}

#undef BMAGIC_SPARKLE_HANDLERS_T
#undef BMAGIC_SPARKLE_HANDLERS
#undef BMAGIC_SPARKLE_WORK
#undef BMAGIC_SPARKLE_IN_USE
