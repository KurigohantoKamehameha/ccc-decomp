#include "game/vec.h"
#include "game/actor.h"
extern void Vfpu_Mat4Identity(Mat44 *);
extern void sceVfpuMatrix4RotX(Mat44 *, Mat44 *, float);
extern void sceVfpuMatrix4RotY(Mat44 *, Mat44 *, float);
extern void sceVfpuMatrix4RotZ(Mat44 *, Mat44 *, float);
extern void Vfpu_Mat4Translate(Mat44 *, Mat44 *, Vec4 *);
extern void *memcpy(void *, const void *, unsigned int);
extern void Actor_UpdateWorldMatrix(Actor *);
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
