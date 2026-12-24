extern "C" {
int Model_ShowMesh(int, void *, int);
}
#include "game/actor.h"
extern "C" char s_cheekShape[];
extern "C" int Actor_ShowCheek(Actor *actor, int p1)
{
    int result = Model_ShowMesh(((int)&actor->resource), (&s_cheekShape), ((p1 != 0) & 0xFF));
    return result;
}
