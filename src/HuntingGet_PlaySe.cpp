#include "game/hunting_get.h"
#include "game/mob.h"
#include "game/hunting_get_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
struct Snd;

static inline void Se(int id, char v = 0)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, v, 0, 0x7F, 0x40);
}

void HuntingGet_PlaySe(HuntingGet *huntingGet)
{
    switch (huntingGet->state) {
    case 0:
        if (((Mob *)huntingGet->mob)->time == 0x1B00)
            Se(0x4D);
        break;
    case 1:
        if (((Mob *)huntingGet->mob)->time == 0x1E00)
            Se(0x22);
        break;
    }
}
