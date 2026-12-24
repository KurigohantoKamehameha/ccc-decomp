#include "game/funcs.h"
#include "game/actor_funcs.h"

extern "C" {
typedef struct SkillData SkillData;

extern SkillData *Master_GetEquipSkill(Actor *actor, int index, int category);
extern int Chara_GetMp(Actor *actor);

int Actor_CanPaySkillCost(Actor *actor, int *requiredCost)
{
    int maxCost = 0;
    if (requiredCost) {
        *requiredCost = 0;
    }

    int index = 0;
    do {
        SkillData *skill = Master_GetEquipSkill(actor, index, 2);
        int kind = SkillData_Get12((int)skill);
        if (kind >= 106 && kind < 109) {
            int cost = SkillData_Get08((int)skill);
            if (maxCost < cost) {
                maxCost = cost;
            }
        }
        ++index;
    } while (index < 2);

    if (requiredCost) {
        *requiredCost = maxCost;
    }
    if (Chara_GetMp(actor) < maxCost) {
        return 0;
    }
    return 1;
}
}
