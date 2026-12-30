#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/chara_flag_funcs.h"

struct X {
    int a;
    int flags;
};

int Battle_HasFoeCharaFlag(struct Battle *battle)
{
    struct BattleUnit *unit = ((struct BattleUnit *)&battle->units);
    struct X *x;
    if (!unit->foe)
        return 0;
    x = CharaFlag_Find(unit->foe->kind);
    if (!x)
        return 0;
    if (x->flags & 1)
        return 1;
    return 0;
}
