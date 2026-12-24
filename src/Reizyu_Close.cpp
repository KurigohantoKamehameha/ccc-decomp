#include "game/reizyu.h"

extern "C" Reizyu *g_Reizyu;

extern "C" void Reizyu_Close(Reizyu *reizyu)
{
    if (g_Reizyu != 0) {
        g_Reizyu->done = 1;
    }
    g_Reizyu = 0;
}
