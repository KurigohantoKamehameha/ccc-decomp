#include "game/bpt_funcs.h"

extern "C" int g_Bpt;

void Bpt_Open(int p0, int p1)
{
    if (g_Bpt == 0) {
        return;
    }
    Bpt_Start((Bpt *)g_Bpt, p0, p1, p1);
}
