#include "game/vec_copy.h"
struct BattleUnit;

struct A {
    int f0, f4, f8, fC, f10, f14, f18;
    Pos3W v;
    unsigned char b30, b31;

    A()
    {
        f18 = -1;
        f14 = -1;
        f0 = -1;
        f4 = 0;
        v = Pos3W(0.0f, 0.0f, 0.0f);
        b30 = 1;
        b31 = 0;
        f8 = 0x5E;
        fC = 7;
        f10 = 0x1007000;
    }
};

extern "C" void BattleUnit_StartHitEffect(int, A);
extern "C" void BattleUnit_PlayActionVoice(int, int);

extern "C" void BattleUnit_ReactToHit(BattleUnit *state)
{
    A a;
    BattleUnit_StartHitEffect((int)state, a);
    BattleUnit_PlayActionVoice((int)state, 6);
}
