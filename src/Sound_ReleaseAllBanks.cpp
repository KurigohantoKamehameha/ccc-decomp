#include "game/funcs.h"
#include "game/sound.h"
extern "C" void Sound_SilenceStreams(Sound *);

extern "C" int Sound_ReleaseAllBanks(Sound *o)
{
    int r = 1;
    int i;
    Sound_SilenceStreams(o);
    for (i = 0; i < 0xF1; i++) {
        if (o->banks[i] != -1)
            Sound_FreeBank((int)(o), i);
    }
    return r;
}
