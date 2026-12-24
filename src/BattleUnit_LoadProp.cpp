#include "game/funcs.h"
struct BattleUnit;

struct Data {
    char bytes[16];

    Data();
    static void *operator new(unsigned int size) throw();
};

struct State {
    char pad[0x10];
    Data *data;
};

extern "C" void BattleProp_Ctor(Data *data);
extern "C" int BattleProp_LoadModel(Data *data, int first, float speed);
extern "C" int BattleProp_LoadMotions(Data *data, int second);
extern "C" void BattleUnit_DeleteProp(State *state);

inline void *Data::operator new(unsigned int size) throw()
{
    return Mem_New(size);
}

inline Data::Data()
{
    BattleProp_Ctor(this);
}

extern "C" int BattleUnit_LoadProp(BattleUnit *state, int first, int second, float speed)
{
    if (!(first | second)) {
        return 0;
    }

    Data *data = new Data;
    ((State *)state)->data = data;
    if (!data) {
        return 0;
    }
    if (!BattleProp_LoadModel(data, first, speed)) {
        BattleUnit_DeleteProp((State *)state);
        return 0;
    }
    if (second && !BattleProp_LoadMotions(((State *)state)->data, second)) {
        BattleUnit_DeleteProp((State *)state);
        return 0;
    }
    return 1;
}
