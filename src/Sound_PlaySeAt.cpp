#include "game/sound_globals.h"

extern "C" int Sound_PlaySeAtPos(int, int, int);

extern "C" void Sound_PlaySeAt(int p0, int p1, float arg2, float arg3, float arg4, float arg5)
{
    Sound_PlaySeAtPos((int)g_Sound, p0, p1);
}
