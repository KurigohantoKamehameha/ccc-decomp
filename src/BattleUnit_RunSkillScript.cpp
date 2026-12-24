#include "game/battle_skills.h"

extern "C" {
int SkillMotion_ToAction(int);
void BattleUnit_StartAction(BattleUnit *, int);
void Script_PrepareSubAt(void *, int, int);
int Skill_GetMpCost(int, Actor *, unsigned char);

int BattleUnit_RunSkillScript(BattleUnit *unit, int skill)
{
    BattleUnit_StartAction(unit, SkillMotion_ToAction(SkillData_Get18(skill)));
    Script_PrepareSubAt(unit->script, 0, unit->skills[skill]);
    int cost = 0;
    if (!HasEffect((Effects *)unit->effects, 27))
        cost = Skill_GetMpCost(skill, unit->actor, 0);
    Chara_AddMp(unit->actor, (int)(0u - cost));
    ++unit->uses;
    return cost;
}
}
