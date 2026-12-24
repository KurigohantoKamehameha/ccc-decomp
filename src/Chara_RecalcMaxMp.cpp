#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/master_param_funcs.h"

struct P {
    int a;
    int b;
};

void Chara_RecalcMaxMp(Actor *actor, unsigned char f)
{
    if (actor->charaId != -1) {
        struct P p;
        p.a = (int)actor->data;
        p.b = actor->charaId;
        MasterParam_CalcMaxMp((State *)&p, f);
    }
}
