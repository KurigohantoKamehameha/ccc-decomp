#include "game/enemy_id_funcs.h"

inline int ClampR(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

int EnemyId_GetIndex(int item)
{
    int id = item;
    int r;
    if (id >= 57 && id < 152)
        r = ClampR(item - 57, 0, 109);
    else
        r = -1;
    return r;
}
