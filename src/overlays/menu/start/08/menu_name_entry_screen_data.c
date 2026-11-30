#include "start_08.h"

static NameEntryLabels s_NameEntryLabels      = {"Next", "Back", "Quit", "Start"};
static char            s_NameEntryFormats[24] = "*" T_END "$\x01"
                                                "%3d" T_END "%3d/   " T_END "   /%3d";
