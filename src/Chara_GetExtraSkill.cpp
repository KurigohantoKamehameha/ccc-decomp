#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/skill_funcs.h"

extern "C" {
int Chara_GetExtraSkill(Actor *actor, int index, unsigned char mode)
{
    int skill = -1;
    if (actor->skillTable && index < 6) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            int set = actor->charaId;
            const short *table = actor->skillTable;
            if (set >= 0x28 && set < 0x42) {
                skill = ServantSkill_Get(actor->id, set, 1, index, mode);
            } else {
                skill = table[index + 21];
            }
            break;
        }
        case 2:
            skill = actor->skillTable[index + 21];
            break;
        }
    }

    if (skill != -1) {
        int selected = -1;
        if (Skill_TryPayMp(skill, actor, 0)) {
            selected = skill;
        }
        skill = selected;
    }
    return skill;
}
}
