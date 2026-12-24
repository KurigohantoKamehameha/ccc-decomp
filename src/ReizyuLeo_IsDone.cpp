#include "game/reizyu_leo_funcs.h"

extern "C" int g_ReizyuLeo;

int ReizyuLeo_IsDone(void)
{
    return g_ReizyuLeo;
}
