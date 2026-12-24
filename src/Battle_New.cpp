#include "game/funcs.h"
struct BattleParam;
struct T;
extern "C" T *g_Battle;
extern "C" void Battle_Ctor(T *, int);
extern "C" void Battle_NewStub(void);

extern "C" bool Battle_New(BattleParam *battleParam)
{
    if (!g_Battle) {
        Battle_NewStub();
        T *r = 0;
        T *p = (T *)Mem_New(0x45C);
        if (p) {
            Battle_Ctor(p, (int)battleParam);
            r = p;
        }
        g_Battle = r;
    }
    return g_Battle != 0;
}
