#include "game/choice.h"

extern "C" Choice* g_Choice;
extern "C" int Choice_IsActive(void){ if (g_Choice == 0) { return 0; } return ((unsigned int)(g_Choice->fB0 ^ 0xA) < 1); }
