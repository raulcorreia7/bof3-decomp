#include "commu01_07.h"

Callback g_Commu01StepHandlers[3]          = {Fairy_Commu01Start, Fairy_Commu01PickCell, Fairy_Commu01DispatchMode};
Callback g_Commu01Step2StepHandlers[3]     = {Fairy_Commu01DispatchMove, Fairy_Commu01DispatchRoom, Fairy_Commu01DispatchMove};
Callback g_Commu01MoveStepHandlers[2]      = {Fairy_Commu01PickJob, Fairy_Commu01PickTarget};
Callback g_Commu01Step2Sub1StepHandlers[6] = {Fairy_Commu01PickRoomJob,  Fairy_Commu01PickRoomTarget, Fairy_Commu01PickRoomType,
                                              Fairy_Commu01PickRoomLine, Fairy_Commu01PickRoomPair,   Fairy_Commu01ConfirmRoom};
