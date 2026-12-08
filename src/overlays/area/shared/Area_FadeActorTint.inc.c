/* Shared by area172/13/func_801F47F0.c and area141/13/func_801F390C.c; verify both images after changes. */
#define AREA_FADE_ACTOR_TINT_BODY(increment)                           \
    do {                                                               \
        s8     tintA;                                                  \
        s8     tintB;                                                  \
        s8     tintC;                                                  \
        Actor* spad;                                                   \
        Actor* spad2;                                                  \
                                                                       \
        spad = g_Self;                                                 \
        spad->pos.x.fixed += spad->vel.x;                              \
        spad->pos.y.fixed += spad->vel.y;                              \
        tintA = spad->tint.delta.r;                                    \
        if (tintA < -0x40) {                                           \
            spad->tint.delta.r = tintA + (increment);                  \
        }                                                              \
        spad2 = g_Self;                                                \
        tintB = spad2->tint.delta.g;                                   \
        if (tintB < -0x40) {                                           \
            spad2->tint.delta.g = tintB + (increment);                 \
            spad2               = g_Self;                              \
        }                                                              \
        tintC = spad2->tint.delta.b;                                   \
        if (tintC < -0x40) {                                           \
            spad2->tint.delta.b = tintC + (increment);                 \
        }                                                              \
        if ((SELF(Actor)->tint.raw & ~0xFFU) == (0xC0C0C0U << 8)) {    \
            SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT; \
            SELF(Actor)->tint.rgb.flags = 0;                           \
            {                                                          \
                Actor* spad      = g_Self;                             \
                spad->tint.rgb.b = 0;                                  \
                spad->tint.rgb.g = 0;                                  \
                spad->tint.rgb.r = 0;                                  \
            }                                                          \
            SELF(Actor)->vars[1] = 0;                                  \
        } else {                                                       \
            g_CurrentActor->script_cursor -= 2;                        \
        }                                                              \
    } while (0)
