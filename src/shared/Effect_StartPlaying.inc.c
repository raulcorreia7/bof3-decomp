/* Raises the effect-playing battle state and clears the effect work record. */
/* Effect_StartPlaying (boss051, boss054, magic001, magic002, magic008, magic015, magic020, magic021, magic054,
   magic056, magic103, magic110, magic111, magic150, magic161, magic169), Effect_StartPlaying_801EFA84 (magic001),
   Effect_StartPlaying_801EF728 (magic008), Effect_StartPlaying_801EFA40 (magic008), Effect_StartPlaying_801EFCFC
   (magic008), Effect_StartPlaying_801EF610 (magic015), Effect_StartPlaying_801EF9B0 (magic015) */
/* The statements of Effect_StartPlaying; each member declares flags. */
#define BATTLE_RAISE_EFFECT_PLAYING()                \
    BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING); \
    Effect_Reset()

/* func_800C1CFC (boss054), func_800C1D7C (boss051), func_801EEE30 (magic002), func_801EEE94 (magic103), func_801EEF08 (magic161), func_801EEFA4 (magic001), func_801EEFA8 (magic021), func_801EEFC4 (magic111), func_801EEFDC (magic008), func_801EF00C (magic150), func_801EF03C (magic169), func_801EF0B8 (magic054), func_801EF114 (magic110), func_801EF17C (magic056), func_801EF1CC (magic015), func_801EF31C (magic020) */
MATCH void Effect_StartPlaying(void) {
    u16* flags;

    BATTLE_RAISE_EFFECT_PLAYING();
}
