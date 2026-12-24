#include "game/battle_skills.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/script_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/skill_motion_funcs.h"

extern "C" {
int BattleUnit_RunSkillScript(BattleUnit *unit, int skill)
{
    BattleUnit_StartAction(unit, SkillMotion_ToAction(SkillData_Get18(skill)));
    Script_PrepareSubAt((Script *)unit->script, 0, unit->skills[skill]);
    int cost = 0;
    if (!HasEffect((Effects *)unit->effects, 27))
        cost = Skill_GetMpCost(skill, unit->actor, 0);
    Chara_AddMp(unit->actor, (int)(0u - cost));
    ++unit->uses;
    return cost;
}
}
