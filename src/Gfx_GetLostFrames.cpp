#include "game/gfx_funcs.h"

extern "C" int g_LostFrames;

int Gfx_GetLostFrames(void)
{
    return g_LostFrames;
}
