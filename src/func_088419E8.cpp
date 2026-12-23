#include "game/battle_skills.h"

extern "C" {
int func_08840180(int);
void func_08841760(BattleUnit *, int);
void Script_PrepareSubAt(void *, int, int);
int Skill_GetMpCost(int, Actor *, unsigned char);

int func_088419E8(BattleUnit *unit, int skill)
{
    func_08841760(unit, func_08840180(SkillData_Get18(skill)));
    Script_PrepareSubAt(unit->script, 0, unit->skills[skill]);
    int cost = 0;
    if (!HasEffect((Effects *)unit->effects, 27)) cost = Skill_GetMpCost(skill, unit->actor, 0);
    Chara_AddMp(unit->actor, (int)(0u - cost));
    ++unit->uses;
    return cost;
}
}
