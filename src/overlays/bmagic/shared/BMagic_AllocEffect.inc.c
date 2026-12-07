/* Claims the first free row of the effect slot table and returns its index, or 0xFF when all BMAGIC_EFFECT_COUNT rows are in use. */
/* func_801EF69C (magic166), func_801EF708 (magic158), func_801EF7EC (magic213), func_801EF900 (magic146), func_801EF934 (magic219), func_801EFA20 (magic081), func_801EFB78 (magic223), func_801EFC24 (magic043), func_801EFC8C (magic105), func_801EFCA0 (magic123), func_801EFD4C (magic021), func_801EFE38 (magic058), func_801EFED0 (magic046), func_801EFFFC (magic162, magic168), func_801F02D4 (magic225), func_801F0358 (magic013), func_801F0368 (magic169), func_801F03D4 (magic074, magic076), func_801F03E8 (magic073), func_801F046C (magic144), func_801F0490 (magic059), func_801F0494 (magic053), func_801F04A4 (magic087), func_801F0500 (magic129), func_801F0524 (magic125), func_801F05BC (magic093), func_801F0628 (magic220), func_801F0758 (magic092), func_801F0828 (magic124), func_801F09C4 (magic003), func_801F0B8C (magic226), func_801F0DC0 (magic083), func_801F1110 (magic126) */
MATCH u32 BMagic_AllocEffect(void) {
    u8 index;

    for (index = 0u; index < BMAGIC_EFFECT_COUNT; index++) {
        if ((BMAGIC_EFFECT_SLOTS[index].header.flags & 1u) == 0u) {
            BMAGIC_EFFECT_SLOTS[index].header.flags |= 1u;
            return index;
        }
    }
    return 0xFFu;
}
