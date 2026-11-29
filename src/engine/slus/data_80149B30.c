#include "slus.h"

const struct MenuPanelModeRoutines g_UIMessagePanelModeRoutines = {{
    UI_MessageUpdateWindow,
    UI_MessageUpdateChoicePanel,
    UI_MessageUpdatePresetPanel,
}};
const struct MenuPanelStepRoutines g_UIMessageWindowStepRoutines = {{
    UI_MessageOpenPanel,
    UI_MessageGrowPanel,
    UI_MessageDrawPanel,
    UI_MessageShrinkPanel,
    UI_PanelClose,
}};
const struct MenuPanelStepRoutines g_UIMessageChoiceStepRoutines = {{
    UI_MessageOpenChoicePanel,
    UI_MessageGrowPanel,
    UI_MessageDrawChoicePanel,
    UI_MessageShrinkPanel,
    UI_MessageReleasePanel,
}};
const struct MenuPanelStepRoutines g_UIMessagePresetStepRoutines = {{
    UI_MessageOpenPresetPanel,
    UI_MessageGrowPanel,
    UI_MessageDrawPresetPanel,
    UI_MessageShrinkPanel,
    UI_MessageReleasePanel,
}};
