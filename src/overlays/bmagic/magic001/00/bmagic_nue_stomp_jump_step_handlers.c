#include "magic001_00.h"

StepHandlers3 g_BMagicNueStompJumpStepHandlers = {{BMagic_NueStompJumpStart, BMagic_NueStompEndWhenChildDone_801EFA14, Effect_StartPlaying_801EFA84}};
Callback      D_801EEC48[7]                    = {BMagic_NueStompJumpChildBegin, BMagic_NueStompJumpChildRise, BMagic_NueStompJumpChildHover, BMagic_NueStompJumpChildReturn,
                                                  Effect_PrimeTintOnScriptReady, BMagic_NueStompJumpChildDim,  BMagic_NueStompJumpChildFade};
