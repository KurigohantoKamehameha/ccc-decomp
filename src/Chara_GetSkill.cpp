#include "game/chara_funcs.h"

int Chara_GetSkill(Actor *actor, int index, bool skipCheck, bool variant)
{
    if (index < 10) {
        return Chara_GetMainSkill(actor, index, skipCheck, variant);
    }
    return Chara_GetSpecialSkill(actor, skipCheck, variant, skipCheck);
}
