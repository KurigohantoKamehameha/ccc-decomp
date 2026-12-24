#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/choice_globals.h"

int Choice_ClearBg(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return g_Choice->row;
}
