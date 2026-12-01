#include "magic064_03.h"

StepHandlers3 g_BMagicWeretigerCopyStepHandlers = {{BMagic_WeretigerNextStep, BMagic_WeretigerCopyDispatch, Effect_End}};
StepHandlers5 D_801EEC5C                        = {{BMagic_WeretigerBurstStart, BMagic_WeretigerBurstSpawn, BMagic_WeretigerBurstGrow, BMagic_WeretigerBurstWaitOwner, BMagic_WeretigerBurstEnd}};
