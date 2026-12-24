#include "game/choice.h"
#include "game/choice_funcs.h"

extern "C" Choice *g_Choice;

int Choice_ClearBg(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return g_Choice->row;
}
