#include "game/battle_movement.h"
#include "game/battle_funcs.h"
#include "game/battle_side_funcs.h"

struct Side {
    int w[67];

    Side() { BattleSide_Ctor((BattleSide *)this); }

    ~Side() { BattleSide_Dtor((BattleSide *)this, 2); }
};

inline Side *Ptr(Battle *battle, int i)
{
    Side *s = ((Side *)&battle->side);
    return s + i;
}

inline Side GetSide(Battle *battle, int i)
{
    if (i >= 0 && i < 2)
        return *Ptr(battle, i);
    Side t;
    return t;
}

extern "C" Side Battle_GetSide(int i)
{
    Battle *b = Battle_Get();
    if (b)
        return GetSide(b, i);
    Side t;
    return t;
}
