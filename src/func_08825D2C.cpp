extern "C" {
#include "game/actor.h"

#include "game/funcs.h"

struct SkillDamage {
    unsigned char preview;
    char pad01[3];
    int skill;
    int pad08;
    int hp, mp, reduction;
    float bonus, resistance;
    char pad20[0x10];
    float multiplier;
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

int func_08825D2C(Actor *source, Actor *target, SkillDamage *hit, unsigned char drainMp)
{
    float base = func_08827F80(source);
    if (base >= 128.0f) base = (base - 128.0f) * 0.25f + 128.0f;
    float power = func_08829600(source) + base;
    float attack = power * func_08829600(source) / 8.0f + base;
    float scale = (320.0f - func_08827F80(target)) / 256.0f;
    attack = scale * attack;
    if (hit->multiplier != -1.0f)
        attack = hit->multiplier * attack;
    else
        attack = (SkillData_Get10(hit->skill) / 100.0f) * attack;
    float modifier = (hit->bonus + 16.0f) / 16.0f * (16.0f - hit->resistance) / 16.0f
                   * (int)(256u - hit->defense) / 256.0f;
    float factor = 1.0f;
    unsigned char kind = 0;
    int roll = func_08825CC4(kind, 240, 271);
    int amount = (int)(attack * modifier * factor * roll / 256.0f);
    int hp = amount;
    int mp = 0;
    hp = AtLeast(hp, 0);
    if (hit->reduction == 1) hp = (int)(hp / 16.0f);
    else if (hit->reduction == 2) hp = (int)(hp * 0.5f);
    if (drainMp) {
        mp = hp;
        hit->mp = mp;
    } else {
        hit->hp = hp;
    }
    int result = hp > 0;
    if (hit->reduction) result = 0;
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
