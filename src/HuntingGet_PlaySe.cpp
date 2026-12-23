#include "game/funcs.h"
#include "game/protos.h"
#include "game/hunting_get.h"
struct Snd;
extern "C" Snd *g_Sound;
static inline void Se(int id, char v = 0) { Sound_PlaySeIndex(g_Sound, id, v, 0, 0x7F, 0x40); }
struct M { char p[0x20]; int f20; };

extern "C" void HuntingGet_PlaySe(HuntingGet *o)
{
    switch (o->state) {
    case 0:
        if (((M *)o->mob)->f20 == 0x1B00)
            Se(0x4D);
        break;
    case 1:
        if (((M *)o->mob)->f20 == 0x1E00)
            Se(0x22);
        break;
    }
}
