#include "game/sg.h"

extern "C" Sg *g_Sg;

extern "C" void Sg_Close(void)
{
    if (g_Sg) {
        g_Sg->done = 1;
        g_Sg = 0;
    }
}
