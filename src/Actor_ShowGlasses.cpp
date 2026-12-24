extern "C" {
int Model_ShowMesh(int, void *, int);
}
#include "game/actor.h"
extern "C" char s_glassShape[];
extern "C" int Actor_ShowGlasses(Actor *actor, int p1)
{
    int result = Model_ShowMesh(((int)&actor->resource), (&s_glassShape), ((p1 != 0) & 0xFF));
    return result;
}
