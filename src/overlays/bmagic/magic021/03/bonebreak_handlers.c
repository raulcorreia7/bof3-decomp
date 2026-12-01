#include "magic021_03.h"

Callback g_BMagicEffectModeHandlers[2] = {BMagic_BonebreakRunStep, BMagic_BonebreakMoteRun};

Callback g_BMagicBonebreakMoteHandlers[3] = {BMagic_BonebreakMoteLaunch, Effect_CountUpByTwoAndStep, BMagic_BonebreakEffectEnd};
