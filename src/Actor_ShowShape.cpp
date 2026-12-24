#include "game/actor.h"

extern "C" int Model_ShowMesh(int, int, int, int);
extern "C" void Actor_ShowShape(Actor *actor, int name, int p2)
{
    if (name == 0) {
        return;
    }
    Model_ShowMesh(((int)&actor->resource), name, ((p2 != 0) & 0xFF), ((int)&actor->resource));
}
