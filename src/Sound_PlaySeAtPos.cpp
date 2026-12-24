#include "game/sound_funcs.h"

extern "C" {
int Sound_PlaySeAtPos(int snd, int id, void *c, float a, float b, float d, float e)
{
    int h = Sound_PlaySeIndex((Sound *)snd, id, 0, 0, 0x7F, 0x40);
    if (h)
        Sound_UpdateSePos((Sound *)snd, h, (const Vec3 *)c, a, b, d, e);
    return h;
}
}
