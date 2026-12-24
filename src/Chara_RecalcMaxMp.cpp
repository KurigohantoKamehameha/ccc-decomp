#include "game/actor.h"

struct P {
    int a;
    int b;
};

extern "C" void MasterParam_CalcMaxMp(struct P *, unsigned char);

extern "C" void Chara_RecalcMaxMp(Actor *actor, unsigned char f)
{
    if (actor->charaId != -1) {
        struct P p;
        p.a = (int)actor->data;
        p.b = actor->charaId;
        MasterParam_CalcMaxMp(&p, f);
    }
}
