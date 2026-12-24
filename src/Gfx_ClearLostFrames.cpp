#include "game/gfx_funcs.h"

extern "C" int g_LostFrames;

void Gfx_ClearLostFrames(void)
{
    g_LostFrames = 0;
}
