#include "game/atrac_funcs.h"
#include "game/sound_funcs.h"

struct Elem {
    char pad[0x40];
};

struct Owner {
    int f0;
    Elem e[2];
};

struct Holder {
    Elem *p;
    int i;

    Holder(Elem *a, int b)
    {
        i = b;
        p = a;
    }
};

void Sound_CloseStreams(Sound *sound)
{
    Owner *o = (Owner *)sound;
    int i = 0;
    Elem *p = o->e;
    do {
        Holder h(p, i);
        Atrac_CloseFile((Atrac *)h.p);
        i = h.i;
        p = h.p;
        i++;
        p++;
    } while (i < 2);
}
