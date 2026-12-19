#include "game/battle_skills.h"

extern "C" void func_088636B4(SkillUnit *unit, int hp, int mp)
{
    if (HasEffect(&unit->effects, 24)) {
        hp = 0;
        mp = 0;
    }
    func_08826DDC(unit->actor, (int)(0u - hp));
    func_088272C4(unit->actor, (int)(0u - mp));
}
