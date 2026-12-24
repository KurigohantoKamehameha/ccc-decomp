#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/choice_globals.h"

void Choice_Prepare(int p0)
{
    if (g_Choice != 0) {
        g_Choice->rowCount = p0;
        return;
    }
    return;
}
