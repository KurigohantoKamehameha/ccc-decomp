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

int Chara_GetLevel(Actor *);
int Chara_GetMagic(Actor *);
int Random_Range(unsigned char, int, int);
void Chara_AddHp(Actor *, int);
void Chara_AddMp(Actor *, int);

static inline int AtLeast(const int &amount, const int &minimum)
{
    return amount < minimum ? minimum : amount;
}

int Damage_CalcMagic(Actor *source, Actor *target, SkillDamage *hit, unsigned char drainMp)
{
    float base = Chara_GetMagic(source);
    if (base >= 128.0f)
        base = (base - 128.0f) * 0.25f + 128.0f;
    float power = Chara_GetLevel(source) + base;
    float attack = power * Chara_GetLevel(source) / 8.0f + base;
    float scale = (320.0f - Chara_GetMagic(target)) / 256.0f;
    attack = scale * attack;
    if (hit->multiplier != -1.0f)
        attack = hit->multiplier * attack;
    else
        attack = (SkillData_Get10(hit->skill) / 100.0f) * attack;
    float modifier =
        (hit->bonus + 16.0f) / 16.0f * (16.0f - hit->resistance) / 16.0f * (int)(256u - hit->defense) / 256.0f;
    float factor = 1.0f;
    unsigned char kind = 0;
    int roll = Random_Range(kind, 240, 271);
    int amount = (int)(attack * modifier * factor * roll / 256.0f);
    int hp = amount;
    int mp = 0;
    hp = AtLeast(hp, 0);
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
    if (hit->reduction)
        result = 0;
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
