#include "game/choice.h"

extern "C" Choice *g_Choice;

extern "C" int Choice_ClearBg(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return g_Choice->row;
}
