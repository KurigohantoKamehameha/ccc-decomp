#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/flag_funcs.h"
#include "game/master_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/story_flags.h"
#include "game/use_scope_funcs.h"

extern "C" {
extern int g_BlockedSkills;
}

int Skill_IsBlocked(int arg0)
{
    int *var_a0;
    unsigned int var_a1;

    if (Flag_Get(FLAG_SKILLS_BLOCKED) != 0) {
        var_a1 = 0;
        var_a0 = &g_BlockedSkills;
    loop_2:
        var_a1 += 1;
        if (arg0 != *var_a0) {
            var_a0 += 1;
            if (var_a1 >= 6U) {
                return 0;
            }
            goto loop_2;
        }
        return 1;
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
