#include "game/chara_funcs.h"
#include "game/skill_funcs.h"

extern "C" {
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
}
