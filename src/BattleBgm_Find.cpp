#include "game/battle_bgm_funcs.h"

struct E {
    int value, a, b, c;
};

extern "C" E *g_BattleBgmTable;
extern "C" unsigned int g_BattleBgmTableSize;

inline int E2(int a, int b)
{
    int r = 0;
    if (a == b)
        r = 1;
    return r;
}

int BattleBgm_Find(int pa, int pb, int pc)
{
    E *e = g_BattleBgmTable;
    if (!e)
        return -1;
    int x = 1, y = 1, z = 1;
    long long n = g_BattleBgmTableSize;
    if (n > 0) {
        int h1 = e->a, h2 = e->b, h3 = e->c;
        for (;;) {
            x = 1;
            if (h1 >= 0)
                x = E2(h1, pa);
            y = 1;
            if (h2 >= 0)
                y = E2(h2, pb);
            z = 1;
            if (h3 >= 0)
                z = E2(h3, pc);
            if (x && y && z)
                return e->value;
            n -= 16;
            if (n < 16)
                break;
            e++;
            h1 = e->a;
            h2 = e->b;
            h3 = e->c;
        }
        return -1;
    }
    return -1;
}
