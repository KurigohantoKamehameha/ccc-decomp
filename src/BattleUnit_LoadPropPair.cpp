#include "game/funcs.h"
inline void *operator new(unsigned n) { return Mem_New(n); }
struct X { int a[4]; X(); };
struct O { char p[0x10]; X *f10; };
extern "C" int BattleProp_LoadModel(X *, int, float); extern "C" int BattleProp_LoadMotions(X *, int); extern "C" void BattleUnit_DeleteProp(O *);
extern "C" int BattleUnit_LoadPropPair(O *o, int a, int b)
{
    if (!a || !b) return 0;
    o->f10 = new X;
    if (!o->f10) return 0;
    if (!BattleProp_LoadModel(o->f10, a, 0.01f)) {
        BattleUnit_DeleteProp(o);
        return 0;
    }
    if (!BattleProp_LoadMotions(o->f10, b)) {
        BattleUnit_DeleteProp(o);
        return 0;
    }
    return 1;
}
