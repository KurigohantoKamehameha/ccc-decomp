#include "game/choice_funcs.h"
#include "game/choice_globals.h"

void Choice_Commit(int p0)
{
    if (g_Choice == 0) {
        return;
    }
    Choice_SetupParts((Choice *)g_Choice, p0, p0);
    return;
}
