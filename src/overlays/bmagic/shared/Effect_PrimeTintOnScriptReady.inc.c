/* Once the script stream reports ready (Script_AnimStepOnce), sets the work flag 0x20, starts the tint at zero and steps the handler. */
/* func_801EFF28 (magic001), func_801F0024 (magic056) */
MATCH void Effect_PrimeTintOnScriptReady(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.bytes.flags = 1;
        SELF(PartyMember)->tint.bytes.rgb.r = 0;
        SELF(PartyMember)->tint.bytes.rgb.g = 0;
        SELF(PartyMember)->tint.bytes.rgb.b = 0;
        SELF(PartyMember)->header.step += 1;
    }
}
