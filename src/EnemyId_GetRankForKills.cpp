#include "game/chara_id_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/enemy_param_funcs.h"

extern "C" {
typedef struct Param
{
    char p[0x32];
    short v[9];
    char q[0x14];
} Param;

int EnemyId_GetRankForKills(int id, int n)
{
    Param p;
    int r = 0;
    int a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0, i = 0;
    if (CharaId_Kind(id) == 2 && EnemyParam_Copy((EnemyParam *)&p, id, 1)) {
        a = p.v[0];
        b = p.v[1];
        c = p.v[2];
        d = p.v[3];
        e = p.v[4];
        f = p.v[5];
        g = p.v[6];
        h = p.v[7];
        i = p.v[8];
    }
    if (n >= i)
        r = 9;
    else if (n >= h)
        r = 8;
    else if (n >= g)
        r = 7;
    else if (n >= f)
        r = 6;
    else if (n >= e)
        r = 5;
    else if (n >= d)
        r = 4;
    else if (n >= c)
        r = 3;
    else if (n >= b)
        r = 2;
    else if (n >= a)
        r = 1;
    return r;
}
}
