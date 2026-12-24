#include "game/funcs.h"

inline void *operator new(unsigned n)
{
    return Mem_New(n);
}

struct X {
    int a[4];
    X();
};

struct O {
    char p[0x10];
    X *prop;
};

extern "C" int BattleProp_LoadModel(X *, int, float);
extern "C" int BattleProp_LoadMotions(X *, int);
extern "C" void BattleUnit_DeleteProp(O *);

extern "C" int BattleUnit_LoadPropPair(O *unit, int modelFile, int motionFile)
{
    if (!modelFile || !motionFile)
        return 0;
    unit->prop = new X;
    if (!unit->prop)
        return 0;
    if (!BattleProp_LoadModel(unit->prop, modelFile, 0.01f)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    if (!BattleProp_LoadMotions(unit->prop, motionFile)) {
        BattleUnit_DeleteProp(unit);
        return 0;
    }
    return 1;
}
