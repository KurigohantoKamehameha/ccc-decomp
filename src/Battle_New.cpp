#include "game/battle_funcs.h"
#include "game/mem_funcs.h"
#include "game/battle.h"

struct T;

bool Battle_New(BattleParam *battleParam)
{
    if (!g_Battle) {
        Battle_NewStub();
        T *r = 0;
        T *p = (T *)Mem_New(0x45C);
        if (p) {
            Battle_Ctor((Battle *)p, (int)battleParam);
            r = p;
        }
        g_Battle = (Battle *)r;
    }
    return g_Battle != 0;
}
