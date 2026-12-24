#include "game/battle.h"

struct U {
    char p[0x1364];
    unsigned char dead;
};

inline U *Get(U **v, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return v[i];
}

extern "C" int Battle_HasDeadUnit(Battle *battle)
{
    int r = 0;
    for (int i = 0; i < 4; i++) {
        int has = Get(((U **)&battle->units), i) != 0;
        if (has) {
            U *GetValue = Get(((U **)&battle->units), i);
            if (GetValue->dead)
                r = 1;
        }
    }
    return r;
}
