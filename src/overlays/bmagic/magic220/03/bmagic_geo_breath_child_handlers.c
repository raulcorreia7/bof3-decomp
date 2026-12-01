#include "magic220_03.h"

Callback g_BMagicGeoBreathChildHandlers[8] = {BMagic_GeoBreathChildStart, BMagic_GeoBreathChildSwirl,  BMagic_GeoBreathChildBurst,     BMagic_GeoBreathChildJolt,
                                              BMagic_GeoBreathChildQuake, BMagic_GeoBreathChildSettle, Effect_StepWhileTickUnderThree, BMagic_GeoBreathChildEnd};
