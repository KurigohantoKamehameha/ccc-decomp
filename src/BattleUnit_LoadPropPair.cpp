#include "game/funcs.h"
struct BattleUnit;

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

extern "C" int BattleUnit_LoadPropPair(BattleUnit *unit, int modelFile, int motionFile)
{
    if (!modelFile || !motionFile)
        return 0;
    ((O *)unit)->prop = new X;
    if (!((O *)unit)->prop)
        return 0;
    if (!BattleProp_LoadModel(((O *)unit)->prop, modelFile, 0.01f)) {
        BattleUnit_DeleteProp((O *)unit);
        return 0;
    }
    if (!BattleProp_LoadMotions(((O *)unit)->prop, motionFile)) {
        BattleUnit_DeleteProp((O *)unit);
        return 0;
    }
    return 1;
}
