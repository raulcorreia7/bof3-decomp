/* Copies the character id of every party member into D_80144908 and a local list. */
/* func_801FE234 (scena09), func_801FE6F4 (scena10) */
MATCH void Scene_StashPartyExceptRyuAdult(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    HOOK_SCENE_STASH_PARTY_EXCEPT_RYU_ADULT();
    Party_LoadPalettes();
}
