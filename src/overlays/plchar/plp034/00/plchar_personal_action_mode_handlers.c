#include "plp034_00.h"

Callback g_PlCharPersonalActionModeHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubModeHandlers[5] = {func_801CF3C0, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubModeHandlers[3]     = {func_801CFC7C, PlChar_UpdateLinkedFacing, PlChar_ClearPanelModeIfUnused};
