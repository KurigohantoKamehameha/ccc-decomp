#include "game/choice.h"

extern "C" Choice *g_Choice;

extern "C" int Choice_IsDone(void)
{
    if (!(g_Choice == 0)) {
        return (g_Choice->flags & 0x1);
    }
    return 0x1;
}
