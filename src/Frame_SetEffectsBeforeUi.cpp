#include "game/frame_funcs.h"

extern "C" unsigned char g_EffectsBeforeUi;

void Frame_SetEffectsBeforeUi(unsigned char x)
{
    g_EffectsBeforeUi = x;
}
