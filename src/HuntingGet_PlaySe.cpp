#include "game/funcs.h"
#include "game/protos.h"
struct Snd;
extern "C" Snd *g_Sound;
static inline void Se(int id, char v = 0) { Sound_PlaySeIndex(g_Sound, id, v, 0, 0x7F, 0x40); }
struct M { char p[0x20]; int f20; };
struct O { char p[0x48]; M *m; char p2[4]; int state; };
extern "C" void HuntingGet_PlaySe(O *o)
{
    switch (o->state) {
    case 0:
        if (o->m->f20 == 0x1B00)
            Se(0x4D);
        break;
    case 1:
        if (o->m->f20 == 0x1E00)
            Se(0x22);
        break;
    }
}
