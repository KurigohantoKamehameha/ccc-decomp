#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Actor_SetRotY(Actor *actor, float y)
{
    Vec4 pos;
    Mat44 matrix;
    actor->rot.y = y;
    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotX(&matrix, &matrix, actor->rot.x);
    sceVfpuMatrix4RotY(&matrix, &matrix, actor->rot.y);
    sceVfpuMatrix4RotZ(&matrix, &matrix, actor->rot.z);
    Vfpu_Mat4Translate(&matrix, &matrix, &pos);
    memcpy((Mat44 *)&actor->right, &matrix, sizeof(matrix));
    Actor_UpdateWorldMatrix(actor);
}
}
