#include "game/libc_funcs.h"
#include "game/action.h"
#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/damage_funcs.h"
#include "game/random_funcs.h"
#include "game/skill_data_funcs.h"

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

static inline int AtLeast(const int &amount, const int &minimum)
{
    return amount < minimum ? minimum : amount;
}

bool Damage_CalcMagic(Actor *source, Actor *target, SkillDamage *hit, unsigned char drainMp)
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
    bool result = hp > 0;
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

unsigned char Damage_CalcItem(
    void *context, int power, Actor *source, Actor *target, Action *hit, unsigned char drainMp)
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
    unsigned char result = hp > 0;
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

struct A;

struct DamageView {
    int preview, power;
    bool crit;
    int damage, mp, reduction;
    float attackMod, defenseMod, critMod;
    unsigned char canCrit;
    char p25[3];
    float multiplier;
    int damageCut, critBonus;
};

struct Rng {
    unsigned int s, f4;

    Rng() : s(rand()) {}

    unsigned short next()
    {
        s = s * 0x343FD + 0x269EC3;
        return (s >> 16) & 0x7FFF;
    }
};

inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int ClampLow(int value, const int &minimum)
{
    return value < minimum ? minimum : value;
}

inline int Roll()
{
    Rng rng;
    return rng.next() % 100 + 1;
}

inline float Def(A *b)
{
    float def = Chara_GetEndurance((Actor *)b);
    return 512.0f - def;
}

inline void Floor(float &value, const float &minimum)
{
    float result = value;
    if (!(minimum <= value))
        result = minimum;
    value = result;
}

inline int Range(const int &a, int b, int c)
{
    return Random_Range(a, b, c);
}

extern "C" bool Damage_CalcPhysical(void *actor, void *b, DamageView *damageView)
{
    float zero = 0.0f;
    float atk = Chara_GetStrength((Actor *)actor);
    if (!(atk < 128.0f))
        atk = (atk - 128.0f) * 0.25f + 128.0f;
    float lv = Chara_GetLevel((Actor *)actor) + atk;
    atk = lv * Chara_GetLevel((Actor *)actor) * 0.125f + atk;
    float def = Def((A *)b) * 0.001953125f;
    float total = atk * def;
    float rate = damageView->multiplier;
    if (rate == -1.0f)
        rate = damageView->power / 100.0f;
    else
        rate = damageView->multiplier;
    float guard = (damageView->attackMod + 16.0f) * 0.0625f * (16.0f - damageView->defenseMod) * 0.0625f *
                  (0x100 - damageView->damageCut) * 0.00390625f;
    Floor(guard, 0.0f);
    float crit = 1.0f;
    if (damageView->canCrit && !damageView->reduction) {
        float k = (Chara_GetLuck((Actor *)actor) - Chara_GetAgility((Actor *)b) + 100) * 25.0f;
        int c = Clamp(
            (int)(k / (0x200 - Chara_GetLuck((Actor *)actor)) + damageView->critMod) + damageView->critBonus, 0, 100);
        if (c > 0) {
            if (Roll() <= c) {
                damageView->crit = true;
                crit = 1.5f;
            }
        }
    }
    float luck = (Chara_GetAgility((Actor *)actor) - Chara_GetAgility((Actor *)b)) * 0.5f;
    int bot, top;
    if (!(luck <= zero)) {
        top = (int)(luck + 271.0f);
        bot = 0xF0;
    } else {
        top = 0x10F;
        bot = (int)(luck + 240.0f);
    }
    int low = 0;
    int r = Range(low, bot, top);
    int dmg = ClampLow((int)(rate * total * guard * crit * r * 0.00390625f), 0);
    int v = dmg;
    if (damageView->reduction == 1)
        v = (int)(dmg / 10.0f);
    else if (damageView->reduction == 2)
        v = (int)(dmg * 0.5f);
    damageView->damage = v;
    bool hit = v > 0;
    if (damageView->reduction)
        hit = 0;
    return hit;
}
