#include "game/funcs.h"
inline void *operator new(unsigned n) { return Mem_New(n); }
struct X { int a[4]; X(); };
struct O { char p[0x10]; X *f10; };
extern "C" int BattleProp_LoadModel(X *, int, float); extern "C" int BattleProp_LoadMotions(X *, int); extern "C" void BattleUnit_DeleteProp(O *);
extern "C" int BattleUnit_LoadPropPair(O *unit, int modelFile, int motionFile)
{
    if (!modelFile || !motionFile) return 0;
    unit->f10 = new X;
    if (!unit->f10) return 0;
    if (!BattleProp_LoadModel(unit->f10, modelFile, 0.01f)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    if (!BattleProp_LoadMotions(unit->f10, motionFile)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    return 1;
}
