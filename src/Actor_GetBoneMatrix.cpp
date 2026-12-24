#include "game/actor.h"

extern "C" void Model_GetWorldMatrixById(void *, int, void *);
extern "C" void *memcpy(void *, const void *, unsigned);
extern "C" int Actor_GetBoneMatrix(struct Actor *actor, int id, void *dst)
{
    char buf[0x40];
    Model_GetWorldMatrixById(&actor->resource.flags, id, buf);
    memcpy(dst, buf, 0x40);
    return 1;
}
