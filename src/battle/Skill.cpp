#include "game/actor.h"
#include "game/battle_unit.h"
#include "game/chara_funcs.h"
#include "game/damage_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/flag_funcs.h"
#include "game/libc_funcs.h"
#include "game/master_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/skill_motion_funcs.h"
#include "game/story_flags.h"
#include "game/use_scope_funcs.h"

extern "C" {
extern int g_BlockedSkills[6];
}

int Skill_IsBlocked(int skillId)
{
    if (Flag_Get(FLAG_SKILLS_BLOCKED)) {
        for (unsigned int i = 0; i < 6; i++) {
            if (skillId == g_BlockedSkills[i])
                return 1;
        }
    }
    return 0;
}

int Skill_GetMpCost(int id, Actor *actor, unsigned char force)
{
    int type, value, cost, maximum, current;
    if (id < 0 || id >= 0x212)
        return 0;
    if (((const unsigned char *)actor)[0x1B98] && !force)
        return 0;
    type = SkillData_Get06(id);
    value = SkillData_Get08(id);
    cost = 0;
    maximum = Chara_GetMaxMp(actor);
    current = Chara_GetMp(actor);
    switch (type) {
    case 0:
        cost = 0;
        break;
    case 1:
        cost = value;
        break;
    case 2:
        cost = (int)(maximum * (value / 100.0f));
        break;
    case 3:
        cost = (int)(current * (value / 100.0f));
        break;
    case 4:
        cost = value;
        break;
    }
    return Master_ScaleMpCost(cost, actor);
}

int Skill_TryPayMp(int id, void *actor, unsigned char apply)
{
    int cost, result;
    if (id < 0 || id >= 0x212)
        return 0;
    cost = Skill_GetMpCost(id, (Actor *)actor, 0);
    result = Chara_GetMp((Actor *)actor) - cost >= 0;
    if (result && apply)
        Chara_AddMp((Actor *)actor, -cost);
    return result;
}

int Skill_GetIcon(int id)
{
    int r;
    if (id == 999) {
        r = 0x1340049;
    } else {
        int t = SkillData_Get04(id);
        int k, c;
        SkillData_Get0E(id);
        k = SkillData_Get26(id);
        c = SkillData_Get0C(id);
        if (t == 4) {
            if (k == 4)
                r = 0x1340003;
            else if (c == 0)
                r = 0x1340000;
            else
                r = 0x1340002;
        } else if (t == 3)
            r = 0x134004A;
        else if (t == 2)
            r = 0x1340048;
        else
            r = 0x1340047;
    }
    return r;
}

int Skill_IsInScope(int p0, int p1)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 530) == 0) {
        return 0;
    }
    int r0 = SkillData_Get16(p0);
    int r1 = UseScope_Matches(p1, r0);
    return r1;
}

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

inline int RF14(SkillParams *skillParams)
{
    return skillParams->reduction;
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
    skill = SkillData_Get10(skillParams->id);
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

static inline void SetupHit(void *actor, SkillParams *zzr, int *type, int want, Hit &h)
{
    int *tp = type;
    h.skill = SkillData_Get10(zzr->id);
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
}

bool Skill_Apply(void *self, void *actor, SkillParams *zzr, int *type)
{
    bool ret = false;
    int d;
    int t = SkillData_Get0E(zzr->id);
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
        SetupHit(actor, zzr, type, want, h);
        bool v = Damage_CalcPhysical(self, actor, (DamageView *)&h);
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
        float atk = (float)(zzr->startHp * SkillData_Get10(zzr->id)) / 100.0f;
        float eva = -*(float *)(int *)&zzr->targetCritMod;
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
        float x = (float)(Chara_GetHp((Actor *)actor) * SkillData_Get10(zzr->id)) / hund;
        float y = zero;
        if (*type == k)
            y = (float)(Chara_GetMp((Actor *)actor) * SkillData_Get10(zzr->id)) / hund;
        float z = (256 - zzr->damageCut) * 0.00390625f;
        int a = AtLeast((int)(x * z), 0);
        int b = AtLeast((int)(y * z), 0);
        int hit = a > 0;
        zzr->hp = a;
        zzr->mp = b;
        d = b;
        ret = *type == k ? a > 0 || b > 0 : a > 0;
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
        float x = (float)(Chara_GetMaxHp((Actor *)actor) * SkillData_Get10(zzr->id)) / 100.0f;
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

int SkillMotion_ToAction(int id)
{
    int result = -1;
    switch (id) {
    case 1300:
        result = 20;
        break;
    case 1310:
        result = 21;
        break;
    case 1320:
        result = 22;
        break;
    case 1330:
        result = 23;
        break;
    case 1400:
        result = 24;
        break;
    case 1410:
        result = 25;
        break;
    case 1420:
        result = 26;
        break;
    case 1430:
        result = 27;
        break;
    case 1440:
        result = 28;
        break;
    case 1450:
        result = 29;
        break;
    case 1600:
    case 1601:
        result = 31;
        break;
    }
    return result;
}
