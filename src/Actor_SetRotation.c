#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/actor.h"
extern void sceVfpuMatrix4RotX(Mat44 *, Mat44 *, float);
extern void sceVfpuMatrix4RotY(Mat44 *, Mat44 *, float);
extern void sceVfpuMatrix4RotZ(Mat44 *, Mat44 *, float);
extern void func_08998CAC(Mat44 *, Mat44 *, Vec4 *);
extern void *memcpy(void *, const void *, unsigned int);
extern void Actor_UpdateWorldMatrix(Actor *);
void Actor_SetRotation(Actor *s, const Vec4 *angle)
{
    Vec4 pos;
    Mat44 matrix;
    s->rot.x = angle->x;
    s->rot.y = angle->y;
    s->rot.z = angle->z;
    Vec4 *current = ((Vec4 *)&s->rot);
    s->resource.rotation.x = current->x;
    s->resource.rotation.y = current->y;
    s->resource.rotation.z = current->z;
    pos.x = s->pos.x;
    pos.y = s->pos.y;
    pos.z = s->pos.z;
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotX(&matrix, &matrix, s->rot.x);
    sceVfpuMatrix4RotY(&matrix, &matrix, s->rot.y);
    sceVfpuMatrix4RotZ(&matrix, &matrix, s->rot.z);
    func_08998CAC(&matrix, &matrix, &pos);
    memcpy(((Mat44 *)&s->right), &matrix, sizeof(matrix));
    Actor_UpdateWorldMatrix(s);
}
