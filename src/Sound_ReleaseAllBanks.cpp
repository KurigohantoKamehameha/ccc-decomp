#include "game/sound.h"
#include "game/sound_funcs.h"

int Sound_ReleaseAllBanks(Sound *o)
{
    int r = 1;
    int i;
    Sound_SilenceStreams(o);
    for (i = 0; i < 0xF1; i++) {
        if (o->banks[i] != -1)
            Sound_FreeBank(o, i);
    }
    return r;
}
