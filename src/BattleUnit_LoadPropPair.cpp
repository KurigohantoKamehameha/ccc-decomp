#include "game/battle_prop_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/mem_funcs.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct X {
    int a[4];
    X();
};

struct O {
    char p[0x10];
    X *prop;
};

int BattleUnit_LoadPropPair(BattleUnit *unit, int modelFile, int motionFile)
{
    if (!modelFile || !motionFile)
        return 0;
    ((O *)unit)->prop = new X;
    if (!((O *)unit)->prop)
        return 0;
    if (!BattleProp_LoadModel((BattleProp *)(((O *)unit)->prop), modelFile, 0.01f)) {
        BattleUnit_DeleteProp((BattleUnit *)((O *)unit));
        return 0;
    }
    if (!BattleProp_LoadMotions((BattleProp *)(((O *)unit)->prop), motionFile)) {
        BattleUnit_DeleteProp((BattleUnit *)((O *)unit));
        return 0;
    }
    return 1;
}
