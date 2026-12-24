#include "game/choice.h"
#include "game/choice_funcs.h"

extern "C" Choice *g_Choice;

int Choice_IsActive(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return ((unsigned int)(g_Choice->step ^ 0xA) < 1);
}
