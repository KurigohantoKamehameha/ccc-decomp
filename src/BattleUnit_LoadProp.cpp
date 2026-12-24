#include "game/battle_prop_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/mem_funcs.h"

struct Data {
    char bytes[16];

    Data();
    static void *operator new(unsigned int size) throw();
};

struct State {
    char pad[0x10];
    Data *data;
};

inline void *Data::operator new(unsigned int size) throw()
{
    return Mem_New(size);
}

inline Data::Data()
{
    BattleProp_Ctor((BattleProp *)this);
}

int BattleUnit_LoadProp(BattleUnit *state, int first, int second, float speed)
{
    if (!(first | second)) {
        return 0;
    }

    Data *data = new Data;
    ((State *)state)->data = data;
    if (!data) {
        return 0;
    }
    if (!BattleProp_LoadModel((BattleProp *)data, first, speed)) {
        BattleUnit_DeleteProp((BattleUnit *)((State *)state));
        return 0;
    }
    if (second && !BattleProp_LoadMotions((BattleProp *)(((State *)state)->data), second)) {
        BattleUnit_DeleteProp((BattleUnit *)((State *)state));
        return 0;
    }
    return 1;
}
