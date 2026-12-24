#include "game/sound.h"
#include "game/sound_funcs.h"

extern "C" char *g_SoundBankFiles[0xF1];

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

int Sound_LoadBank(Sound *s, int id)
{
    if (id < 0 || id >= 0xF1)
        return 0;
    R<char> name(g_SoundBankFiles[id]);
    int r = 0;
    if (s->banks[id] != -1)
        return 0;
    s->banks[id] = Sound_LoadPbd(s, name.p);
    if (s->banks[id] != -1)
        r = 1;
    return r;
}
