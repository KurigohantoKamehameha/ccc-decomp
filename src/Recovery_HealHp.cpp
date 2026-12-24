#include "game/chara_funcs.h"
#include "game/random_funcs.h"
#include "game/recovery_funcs.h"

extern "C" {
int Recovery_HealHp(Actor *source, Actor *target, int amount, unsigned char kind)
{
    int base = Chara_GetLevel(source);
    float value = ((float)((int)((unsigned int)base + (unsigned int)amount + 32u)) * 0.5f) * (float)amount;
    int scale = Random_Range(kind, 240, 271);
    int total = (int)((value * (float)scale) * (1.0f / 256.0f));
    if (total > 0)
        Chara_AddHp(target, total);
    return total;
}
}
