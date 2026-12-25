#include "game/recovery.h"
#include "game/chara_funcs.h"
#include "game/random_funcs.h"
#include "game/recovery_funcs.h"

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

int Recovery_HealHpPercent(Actor *source, Actor *target, int percent, unsigned char arg3)
{
    int total = (int)((float)(Chara_GetMaxHp(target) * percent) / 100.0f);
    if (total > 0)
        Chara_AddHp(target, total);
    return total;
}

int Recovery_HealMp(Actor *unused, Actor *target, int amount, int percent, unsigned char random)
{
    float scaled = (float)((int)((unsigned)percent * (unsigned)amount)) / 100.0f;
    int factor = Random_Range(random, 240, 271);
    int result = (int)((scaled * (float)factor) * (1.0f / 256.0f));
    if (result > 0)
        Chara_AddMp(target, result);
    return result;
}

int Recovery_HealMpPercent(Actor *source, Actor *target, int percent, unsigned char arg3)
{
    int total = (int)((float)(Chara_GetMaxMp(target) * percent) / 100.0f);
    if (total > 0)
        Chara_AddMp(target, total);
    return total;
}

void Recovery_Apply(Actor *source, Actor *target, Recovery *amount, int mode, int value, int extra)
{
    unsigned char kind = 0;
    switch (mode) {
    case 0:
    case 2:
    case 4:
        if (mode == 0 || mode == 4)
            amount->first = Recovery_HealHp(source, target, value, kind);
        if (mode == 2 || mode == 4)
            amount->second = Recovery_HealMp(source, target, value, extra, kind);
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
        if (mode == 1 || mode == 5 || mode == 7 || mode == 8)
            amount->first = Recovery_HealHpPercent(source, target, value, kind);
        if (mode == 3 || mode == 5 || mode == 8)
            amount->second = Recovery_HealMpPercent(source, target, value, kind);
        break;
    }
}

static inline int Percentage(int maximum, int percent)
{
    int product = (int)((unsigned int)maximum * percent);
    return (int)((float)product / 100.0f);
}

void Recovery_ApplyExact(Actor *actor, Recovery *amount, int mode, int value)
{
    switch (mode) {
    case 0:
    case 2:
    case 4:
        if (mode == 0 || mode == 4)
            amount->first = value;
        if (mode == 2 || mode == 4)
            amount->second = value;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
        if (mode == 1 || mode == 5 || mode == 7 || mode == 8)
            amount->first = Percentage(Chara_GetMaxHp(actor), value);
        if (mode == 3 || mode == 5 || mode == 8)
            amount->second = Percentage(Chara_GetMaxMp(actor), value);
        break;
    }
    int first = amount->first;
    if (first > 0)
        Chara_AddHp(actor, first);
    int second = amount->second;
    if (second > 0)
        Chara_AddMp(actor, second);
}
