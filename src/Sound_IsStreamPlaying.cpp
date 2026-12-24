#include "game/at3_funcs.h"
#include "game/sound_funcs.h"

int Sound_IsStreamPlaying(Sound *sound, int x)
{
    if (At3_IsPlaying(x))
        return 1;
    return 0;
}
