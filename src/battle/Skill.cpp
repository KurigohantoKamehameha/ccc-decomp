#include "game/addr.h"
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

int Skill_IsBlocked(Addr skillId)
{
    if (Flag_Get(FLAG_SKILLS_BLOCKED)) {
        for (unsigned int i = 0; i < 6; i++) {
            if (skillId == g_BlockedSkills[i])
                return 1;
        }
    }
    return 0;
}

int Skill_GetMpCost(Addr id, Actor *actor, unsigned char force)
{
    int type, value, cost, maximum, current;
    if (id < 0 || id >= 0x212)
        return 0;
    if (actor->freeSkills && !force)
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

int Skill_TryPayMp(Addr id, void *actor, unsigned char apply)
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

int Skill_GetIcon(Addr id)
{
    int icon;
    if (id == 999) {
        icon = 0x1340049;
    } else {
        int kind = SkillData_Get04(id);
        int useCond, target;
        SkillData_Get0E(id);
        useCond = SkillData_Get26(id);
        target = SkillData_Get0C(id);
        if (kind == 4) {
            if (useCond == 4)
                icon = 0x1340003;
            else if (target == 0)
                icon = 0x1340000;
            else
                icon = 0x1340002;
        } else if (kind == 3)
            icon = 0x134004A;
        else if (kind == 2)
            icon = 0x1340048;
        else
            icon = 0x1340047;
    }
    return icon;
}

int Skill_IsInScope(int id, int scope)
{
    if (id < 0)
        return 0;
    if (id >= 530)
        return 0;
    return UseScope_Matches(scope, SkillData_Get16(id));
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

    inline void Fill(SkillParams *r);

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

inline void Set(Hit &hit, int skill, SkillParams *skillParams, int kind, void *target)
{
    hit.skill = skill;
    hit.reduction = skillParams->reduction ? 2 : 0;
    hit.preview = skillParams->preview;
    hit.canCrit = 0;
    hit.attackMod = skillParams->attackMod;
    hit.defenseMod = skillParams->defenseMod;
    hit.critMod = skillParams->critMod;
    hit.multiplier = skillParams->multiplier;
    hit.damageCut = skillParams->damageCut;
    if (kind == 0x21)
        hit.canCrit = (unsigned char)EnemyId_IsSkill21Target((int)Chara_GetParamId((Actor *)target));
}

static inline void SetupHit(void *actor, SkillParams *zzr, int *type, int want, Hit &h)
{
    int *tp = type;
    h.skill = SkillData_Get10(zzr->id);
    int reduction = zzr->reduction;
    unsigned char preview = zzr->preview;
    int kind = *tp;
    int md = 0;
    if (reduction)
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

bool Skill_Apply(void *user, void *target, SkillParams *params, int *type)
{
    bool landed = false;
    int loss;
    int kind = SkillData_Get0E(params->id);
    *type = kind;
    switch (kind) {
    case 13:
    case 15:
    case 16:
    case 30:
    case 32:
    case 33:
    case 37: {
        int skillKind = 0x21;
        Hit h;
        SetupHit(target, params, type, skillKind, h);
        bool physical = Damage_CalcPhysical(user, target, (DamageView *)&h);
        int hpLoss = h.hp, mpLoss = h.mp;
        params->hp = hpLoss;
        params->mp = mpLoss;
        landed = physical;
        if (h.preview) {
            hpLoss = 0;
            mpLoss = 0;
        }
        Chara_AddHp((Actor *)target, -hpLoss);
        Chara_AddMp((Actor *)target, -mpLoss);
        break;
    }
    case 14:
    case 18:
    case 19:
    case 31:
    case 39: {
        bool isMp = false;
        landed = Damage_CalcMagic((Actor *)user, (Actor *)target, (SkillDamage *)params, isMp);
    } break;
    case 17:
        landed = Damage_CalcMagic((Actor *)user, (Actor *)target, (SkillDamage *)params, 0);
        break;
    case 20: {
        float power = (float)(params->startHp * SkillData_Get10(params->id)) / 100.0f;
        float evasion = -params->targetCritMod;
        int low = ClampR((int)(256.0f - (float)Chara_GetLuck((Actor *)target) * 0.5f + evasion), 0, 256);
        int span = 257 - low;
        Rng rng;
        int roll = ClampR(low + rng.next(rand()) % span, 0, 256);
        int damage = AtLeast((int)(power * roll * 0.00390625f * ((256 - params->damageCut) * 0.00390625f)), 0);
        params->hp = damage;
        loss = params->hp;
        landed = damage > 0;
        if (params->preview)
            loss = 0;
        Chara_AddHp((Actor *)target, -loss);
        break;
    }
    case 21:
    case 35: {
        float zero = 0.0f;
        int bothKind = 0x23;
        float hundred = 100.0f;
        float hpPart = (float)(Chara_GetHp((Actor *)target) * SkillData_Get10(params->id)) / hundred;
        float mpPart = zero;
        if (*type == bothKind)
            mpPart = (float)(Chara_GetMp((Actor *)target) * SkillData_Get10(params->id)) / hundred;
        float takenRate = (256 - params->damageCut) * 0.00390625f;
        int hpLoss = AtLeast((int)(hpPart * takenRate), 0);
        int mpLoss = AtLeast((int)(mpPart * takenRate), 0);
        int hit = hpLoss > 0;
        params->hp = hpLoss;
        params->mp = mpLoss;
        loss = mpLoss;
        landed = *type == bothKind ? hpLoss > 0 || mpLoss > 0 : hpLoss > 0;
        if (params->preview) {
            hpLoss = 0;
            loss = 0;
        }
        Chara_AddHp((Actor *)target, -hpLoss);
        if (*type == bothKind)
            Chara_AddMp((Actor *)target, -loss);
        break;
    }
    case 22:
    case 38: {
        float hpPart = (float)(Chara_GetMaxHp((Actor *)target) * SkillData_Get10(params->id)) / 100.0f;
        float takenRate = (256 - params->damageCut) * 0.00390625f;
        float bothKind = params->reduction ? 0.5f : 1.0f;
        int hpLoss = AtLeast((int)(hpPart * takenRate * bothKind), 0);
        params->hp = hpLoss;
        loss = hpLoss;
        landed = params->hp > 0;
        if (params->preview)
            loss = 0;
        Chara_AddHp((Actor *)target, -loss);
        break;
    }
    case 23:
        Chara_SetHp((Actor *)target, 0);
        break;
    case 24:
        params->hp = 99999;
        landed = 1;
        Chara_AddHp((Actor *)target, -99999);
        break;
    case 34: {
        bool isMp = true;
        landed = Damage_CalcMagic((Actor *)user, (Actor *)target, (SkillDamage *)params, isMp);
    } break;
    case 36:
        break;
    case 40:
        Chara_SetHp((Actor *)target, 0);
        break;
    }
    return landed;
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
