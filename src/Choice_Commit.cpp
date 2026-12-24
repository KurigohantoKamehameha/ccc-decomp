#include "game/choice_funcs.h"

extern "C" int g_Choice;

void Choice_Commit(int p0)
{
    if (g_Choice == 0) {
        return;
    }
    Choice_SetupParts((Choice *)g_Choice, p0, p0);
    return;
}
