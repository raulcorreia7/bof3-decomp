#include "magic078_03.h"

Callback g_BMagicEffectModeHandlers[9] = {BMagic_LeechPowerShellTask, BMagic_LeechPowerOrbTask,      BMagic_LeechPowerShellGrow, Effect_CountDownAndStep,  BMagic_LeechPowerShellAim,
                                          BMagic_LeechPowerSignal,    BMagic_LeechPowerShellWaitOrb, BMagic_LeechPowerRamp,      BMagic_LeechPowerShellEnd};
