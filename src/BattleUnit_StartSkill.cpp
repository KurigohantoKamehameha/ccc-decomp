#include "game/battle_skills.h"

extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/skill_data_funcs.h"

void BattleUnit_StartSkill(BattleUnit *unit, int id, SkillParams params)
{
    if (id < 0 || id >= 530)
        return;
    BattleUnit_RunSkillScript(unit, id);
    unit->skill = id;
    unit->params = params;
    unit->params.id = id;
    unit->pending = 1;
    Battle *battle = Battle_Get();
    if (battle) {
        int *actions = battle->actions;
        int action = actions[battle->actionIdx];
        if (action == 11 || action == 12) {
            if ((action == 11 && unit->side == 0) || (action == 12 && unit->side == 1))
                return;
        }
    }
    int effect = SkillData_Get28(id);
    if (effect != -1)
        BattleUnit_PlayVoice(unit, effect, 0);
}
}
