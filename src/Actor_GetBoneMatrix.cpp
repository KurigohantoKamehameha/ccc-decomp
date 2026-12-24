#include "game/actor_funcs.h"

extern "C" void Model_GetWorldMatrixById(void *, int, void *);
extern "C" void *memcpy(void *, const void *, unsigned);

int Actor_GetBoneMatrix(Actor *actor, int id, AnyMat4 *dst)
{
    char buf[0x40];
    Model_GetWorldMatrixById(&actor->model.flags, id, buf);
    memcpy(dst, buf, 0x40);
    return 1;
}
