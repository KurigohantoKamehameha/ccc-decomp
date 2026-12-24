#include "game/battle_funcs.h"
#include "game/battle_side_funcs.h"

struct Side {
    int w[67];

    Side() { BattleSide_Ctor(this); }

    ~Side() { BattleSide_Dtor(this, 2); }
};

struct Battle {
    char p[0x104];
    Side side[2];

    Side *Ptr(int i)
    {
        Side *s = side;
        return s + i;
    }

    Side GetSide(int i)
    {
        if (i >= 0 && i < 2)
            return *Ptr(i);
        Side t;
        return t;
    }
};

extern "C" Side Battle_GetSide(int i)
{
    Battle *b = Battle_Get();
    if (b)
        return b->GetSide(i);
    Side t;
    return t;
}
