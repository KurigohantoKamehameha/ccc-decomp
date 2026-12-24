#include "game/choice.h"

extern "C" Choice *g_Choice;
extern "C" int Mob_Delete(int);

extern "C" void Choice_Close(void)
{
    if (g_Choice == 0) {
        return;
    }
    Mob_Delete(((int)g_Choice->mob));
    g_Choice->done = 0x1;
    g_Choice = 0;
    return;
}
