/* Turns the character and claims a type 0x1B spawned actor slot; verify every image after a change. */
#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CF8AC (plp578), func_801D0358 (plp678) */
MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}
