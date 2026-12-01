#include "magic056_03.h"

StepHandlers9 g_BMagicSacrificeCloneStepHandlers = {{BMagic_SacrificeCloneStart, Effect_PrimeTintOnScriptReady, BMagic_SacrificeCloneHide, BMagic_SacrificeCloneShow, BMagic_SacrificeCloneCast,
                                                     BMagic_SacrificeCloneHold, BMagic_SacrificeCloneVanish, BMagic_SacrificeCloneReturn, Effect_End}};
