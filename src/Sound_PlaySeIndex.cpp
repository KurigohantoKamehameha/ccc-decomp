#include "game/sound.h"
#include "game/sound_funcs.h"
#include "game/se_globals.h"

extern "C" {

int Sound_PlaySeIndex(Sound *s, int id, unsigned char c, int d, int e, int f)
{
    if (id >= 0 && id < 0x351) {
        SoundEffect se = g_SeTable[id];
        if (s->banks[se.bank] != -1)
            return Sound_PlaySe(s, se.bank, se.cue, se.priority, c, d, e, f);
    }
    return 0;
}
}
