/* Counts the actor wait byte down, reloads it at zero and advances the handler index. */
/* func_801F8730 (scena07), func_801F8D18 (scena08) */
MATCH static void Actor_Wait(Actor* actor) {
    u8 wait;

    wait               = actor->header.step - 1;
    actor->header.step = wait;
    if (!(wait & BYTE_MASK)) {
        actor->header.step = 32;
        actor->header.mode = actor->header.mode + 1;
    }
}
