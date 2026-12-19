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

int func_08829600(Actor *);
int func_08827F80(Actor *);
int func_08825CC4(unsigned char, int, int);
void func_08826DDC(Actor *, int);
void func_088272C4(Actor *, int);

static inline int AtLeast(const int &amount, const int &minimum)
{
    return amount < minimum ? minimum : amount;
}

int func_08825FF0(void *context, int power, Actor *source, Actor *target, Damage *hit, unsigned char drainMp)
{
    float attack = (int)(((unsigned)func_08829600(source) + 8u) * (unsigned)power) / 16.0f;
    float scale = (int)(264u - func_08827F80(target)) / 256.0f;
    attack = scale * attack;
    float modifier = (16.0f - hit->resistance) / 16.0f * (int)(256u - hit->defense) / 256.0f;
    unsigned char kind = 0;
    int roll = func_08825CC4(kind, 240, 271);
    int amount = (int)(attack * modifier * roll / 256.0f);
    int mp = 0;
    int hp = AtLeast(amount, 0);
    if (hit->reduction == 1) hp = (int)(hp / 16.0f);
    else if (hit->reduction == 2) hp = (int)(hp * 0.5f);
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
        if (mp > 0) func_088272C4(target, -mp);
    } else if (hp > 0) func_08826DDC(target, -hp);
    return result;
}
}
