#include "game/damage_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/libc_funcs.h"
#include "game/chara_funcs.h"
#include "game/skill_funcs.h"

inline int RF14(SkillParams *);

struct Hit {
    unsigned char preview;
    int skill;
    unsigned char crit;
    int hp, mp, reduction;
    float attackMod, defenseMod, critMod;
    unsigned char canCrit;
    float multiplier;
    int damageCut, critBonus;

    void Set(SkillParams *r, int) { reduction = RF14(r) ? 2 : 0; }

    void Fill(SkillParams *r);

    Hit()
    {
        preview = 0;
        skill = 0;
        crit = 0;
        mp = 0;
        hp = 0;
        reduction = 0;
        critMod = 0.0f;
        defenseMod = 0.0f;
        attackMod = 0.0f;
        damageCut = 0;
        canCrit = 1;
        multiplier = -1.0f;
        critBonus = 0;
    }
};

struct SkillParams {
    unsigned char preview;
    int skill;
    unsigned char crit;
    int hp, mp, reduction;
    char p18[8];
    float attackMod, defenseMod, critMod;
    int f2C_;
    float multiplier;
    int damageCut, startHp;
};

inline int RF14(SkillParams *skillParams)
{
    return skillParams->reduction;
}

extern "C" {
short SkillData_Get0E(int);
int SkillData_Get10(int);
}

struct Rng {
    int pad[2];
    unsigned int s;
    int e[2];

    unsigned short next(unsigned int v)
    {
        s = v * 0x343FD + 0x269EC3;
        return (s >> 16) & 0x7FFF;
    }
};

inline int AtLeast(const int &a, const int &b)
{
    return a < b ? b : a;
}

inline int ClampR(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

inline void Hit::Fill(SkillParams *skillParams)
{
    reduction = skillParams->reduction ? 2 : 0;
    preview = skillParams->preview;
    canCrit = 0;
    attackMod = skillParams->attackMod;
    defenseMod = skillParams->defenseMod;
    critMod = skillParams->critMod;
    multiplier = skillParams->multiplier;
    damageCut = skillParams->damageCut;
    skill = SkillData_Get10(skillParams->skill);
}

inline void Set(Hit &h, int v, SkillParams *skillParams, int t, void *c)
{
    h.skill = v;
    h.reduction = skillParams->reduction ? 2 : 0;
    h.preview = skillParams->preview;
    h.canCrit = 0;
    h.attackMod = skillParams->attackMod;
    h.defenseMod = skillParams->defenseMod;
    h.critMod = skillParams->critMod;
    h.multiplier = skillParams->multiplier;
    h.damageCut = skillParams->damageCut;
    if (t == 0x21)
        h.canCrit = (unsigned char)EnemyId_IsSkill21Target((int)Chara_GetParamId((Actor *)c));
}

int Skill_Apply(void *self, void *actor, SkillParams *zzr, int *type)
{
    int ret = 0;
    int d;
    int t = SkillData_Get0E(zzr->skill);
    *type = t;
    switch (t) {
    case 13:
    case 15:
    case 16:
    case 30:
    case 32:
    case 33:
    case 37: {
        int want = 0x21;
        Hit h;
        int *tp = type;
        h.skill = SkillData_Get10(zzr->skill);
        int fl = zzr->reduction;
        unsigned char f0 = zzr->preview;
        int kind = *tp;
        int md = 0;
        if (fl)
            md = 2;
        h.reduction = md;
        h.preview = zzr->preview;
        h.canCrit = 0;
        h.attackMod = zzr->attackMod;
        h.defenseMod = zzr->defenseMod;
        h.critMod = zzr->critMod;
        h.multiplier = zzr->multiplier;
        h.damageCut = zzr->damageCut;
        if (kind == want) {
            h.canCrit = (unsigned char)EnemyId_IsSkill21Target((int)Chara_GetParamId((Actor *)actor));
            if (h.canCrit == 1) {
                h.critBonus = 100;
                zzr->crit = 1;
            }
        }
        int v = Damage_CalcPhysical(self, actor, (DamageView *)&h);
        int a = h.hp, b = h.mp;
        zzr->hp = a;
        zzr->mp = b;
        ret = v;
        if (h.preview) {
            a = 0;
            b = 0;
        }
        Chara_AddHp((Actor *)actor, -a);
        Chara_AddMp((Actor *)actor, -b);
        break;
    }
    case 14:
    case 18:
    case 19:
    case 31:
    case 39: {
        bool mp = false;
        ret = Damage_CalcMagic((Actor *)self, (Actor *)actor, (SkillDamage *)zzr, mp);
    } break;
    case 17:
        ret = Damage_CalcMagic((Actor *)self, (Actor *)actor, (SkillDamage *)zzr, 0);
        break;
    case 20: {
        float atk = (float)(zzr->startHp * SkillData_Get10(zzr->skill)) / 100.0f;
        float eva = -*(float *)&zzr->f2C_;
        int lo = ClampR((int)(256.0f - (float)Chara_GetLuck((Actor *)actor) * 0.5f + eva), 0, 256);
        int span = 257 - lo;
        Rng g;
        int n = ClampR(lo + g.next(rand()) % span, 0, 256);
        int q = AtLeast((int)(atk * n * 0.00390625f * ((256 - zzr->damageCut) * 0.00390625f)), 0);
        zzr->hp = q;
        d = zzr->hp;
        ret = q > 0;
        if (zzr->preview)
            d = 0;
        Chara_AddHp((Actor *)actor, -d);
        break;
    }
    case 21:
    case 35: {
        float zero = 0.0f;
        int k = 0x23;
        float hund = 100.0f;
        float x = (float)(Chara_GetHp((Actor *)actor) * SkillData_Get10(zzr->skill)) / hund;
        float y = zero;
        if (*type == k)
            y = (float)(Chara_GetMp((Actor *)actor) * SkillData_Get10(zzr->skill)) / hund;
        float z = (256 - zzr->damageCut) * 0.00390625f;
        int a = AtLeast((int)(x * z), 0);
        int b = AtLeast((int)(y * z), 0);
        int hit = a > 0;
        zzr->hp = a;
        zzr->mp = b;
        d = b;
        ret = *type == k ? (a > 0) | (b > 0) : (a > 0);
        if (zzr->preview) {
            a = 0;
            d = 0;
        }
        Chara_AddHp((Actor *)actor, -a);
        if (*type == k)
            Chara_AddMp((Actor *)actor, -d);
        break;
    }
    case 22:
    case 38: {
        float x = (float)(Chara_GetMaxHp((Actor *)actor) * SkillData_Get10(zzr->skill)) / 100.0f;
        float z = (256 - zzr->damageCut) * 0.00390625f;
        float k = zzr->reduction ? 0.5f : 1.0f;
        int a = AtLeast((int)(x * z * k), 0);
        zzr->hp = a;
        d = a;
        ret = zzr->hp > 0;
        if (zzr->preview)
            d = 0;
        Chara_AddHp((Actor *)actor, -d);
        break;
    }
    case 23:
        Chara_SetHp((Actor *)actor, 0);
        break;
    case 24:
        zzr->hp = 99999;
        ret = 1;
        Chara_AddHp((Actor *)actor, -99999);
        break;
    case 34: {
        bool mp = true;
        ret = Damage_CalcMagic((Actor *)self, (Actor *)actor, (SkillDamage *)zzr, mp);
    } break;
    case 36:
        break;
    case 40:
        Chara_SetHp((Actor *)actor, 0);
        break;
    }
    return ret;
}
