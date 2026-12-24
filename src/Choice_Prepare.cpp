#include "game/choice.h"

extern "C" Choice *g_Choice;

extern "C" void Choice_Prepare(int p0)
{
    if (g_Choice != 0) {
        g_Choice->rowCount = p0;
        return;
    }
    return;
}
