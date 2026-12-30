#include "game/new_skill_params.h"
#include "game/battle_unit_funcs.h"
#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_StartSkill(Battle *battle, int index, int id)
{
    NewSkillParams params;
    BattleUnit_StartSkill(Battle_UnitAt(battle->units, index), id, params);
}
