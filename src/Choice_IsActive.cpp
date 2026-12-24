#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/choice_globals.h"

int Choice_IsActive(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return ((unsigned int)(g_Choice->step ^ 0xA) < 1);
}
