#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" void Sound_PlaySeAt(int p0, int p1, float arg2, float arg3, float arg4, float arg5)
{
    Sound_PlaySeAtPos((int)g_Sound, p0, (void *)p1, arg2, arg3, arg4, arg5);
}
