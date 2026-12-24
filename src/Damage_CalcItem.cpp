extern "C" {
#include "game/actor.h"

struct Damage {
    unsigned char preview;
    char pad01[0x13];
    int hp, mp, reduction;
    char pad20[0x1C];
    float resistance;
    int defense;
};

int Chara_GetLevel(Actor *);
int Chara_GetMagic(Actor *);
int Random_Range(unsigned char, int, int);
void Chara_AddHp(Actor *, int);
void Chara_AddMp(Actor *, int);

static inline int AtLeast(const int &amount, const int &minimum)
{
    return amount < minimum ? minimum : amount;
}

int Damage_CalcItem(void *context, int power, Actor *source, Actor *target, Damage *hit, unsigned char drainMp)
{
    float attack = (int)(((unsigned)Chara_GetLevel(source) + 8u) * (unsigned)power) / 16.0f;
    float scale = (int)(264u - Chara_GetMagic(target)) / 256.0f;
    attack = scale * attack;
    float modifier = (16.0f - hit->resistance) / 16.0f * (int)(256u - hit->defense) / 256.0f;
    unsigned char kind = 0;
    int roll = Random_Range(kind, 240, 271);
    int amount = (int)(attack * modifier * roll / 256.0f);
    int mp = 0;
    int hp = AtLeast(amount, 0);
    if (hit->reduction == 1)
        hp = (int)(hp / 16.0f);
    else if (hit->reduction == 2)
        hp = (int)(hp * 0.5f);
    if (drainMp) {
        mp = hp;
        hit->mp = mp;
    } else {
        hit->hp = hp;
    }
    int result = hp > 0;
    if (hit->preview) {
        hp = 0;
        mp = 0;
    }
    if (drainMp) {
        if (mp > 0)
            Chara_AddMp(target, -mp);
    } else if (hp > 0)
        Chara_AddHp(target, -hp);
    return result;
}
}
