#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/skill_funcs.h"

extern "C" {
int Chara_GetSpecialSkill(Actor *actor, unsigned char skipCheck, unsigned char variant, int arg3)
{
    int skill = -1;
    if (actor->skillTable) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            const short *table = actor->skillTable;
            int set = actor->charaId;

            if (set >= 0x28 && set < 0x42) {
                skill = ServantSkill_Get(actor->id, set, 5, 0, variant);
            } else {
                skill = table[28];
            }
            break;
        }
        }
    }

    if (skill != -1 && !skipCheck) {
        int selected = -1;
        if (Skill_TryPayMp(skill, actor, 0)) {
            selected = skill;
        }
        skill = selected;
    }
    return skill;
}
}
