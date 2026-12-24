#include "game/actor_funcs.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"

int Actor_GetBoneMatrix(Actor *actor, int id, AnyMat4 *dst)
{
    char buf[0x40];
    Model_GetWorldMatrixById((Model *)&actor->model.flags, id, buf);
    memcpy(dst, buf, 0x40);
    return 1;
}
