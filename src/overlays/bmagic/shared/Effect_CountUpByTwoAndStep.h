/* Counts the effect timer (work byte 0x09) up by two; at 0x10 it advances the effect step (work byte 0x02). */
/* func_801EF750 (magic021), func_801EF4D4 (magic041), func_801EF8C4 (magic111), func_801F01A8 (magic131), func_801F061C
   (magic222) */
MATCH static void Effect_CountUpByTwoAndStep(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 16) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}
