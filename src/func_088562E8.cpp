#include "game/save.h"
#include "game/battle_unit.h"
#include "game/battle.h"
struct Ls { BattleUnit *u[4]; };

extern "C" { int Level_GetNextExp(int); void func_088277A0(int, int); void func_088240A4(int); void func_08824074(void); void func_08824088(void); }
inline int Min(int a, int b) { if (a < b) return a; return b; }
extern "C" int func_088562E8(int *exp, int *level)
{
    if (*level >= 99)
        return 0;
    int step = 10;
    if (g_Save.fCE0 < 10 || *exp < 10) {
        int m = Min(g_Save.fCE0, *exp);
        step += m;
        step -= 10;
    }
    g_Save.fCE0 -= step;
    *exp -= step;
    int up = g_Save.fCE0 <= 0;
    if (up) {
        ++*level;
        g_Save.fCCC += 3;
        g_Save.fE9C += 3;
        g_Save.fCE0 = Level_GetNextExp(*level);
        Battle *b = Battle_Get();
        if (b) {
            Ls &l = (*(Ls *)b->units);
            BattleUnit *u = l.u[2];
            if (u) {
                func_088277A0(((int)u->actor), *level);
                func_088240A4(*level);
            }
        }
        func_08824074();
        func_08824088();
    }
    return up;
}
