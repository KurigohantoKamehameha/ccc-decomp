#include "game/vec.h"
#include "game/actor.h"
extern void Vfpu_Mat4Identity(Mat44 *);
extern void func_08998D98(Mat44 *, Mat44 *, float);
extern void func_08998D3C(Mat44 *, Mat44 *, float);
extern void func_08998CE0(Mat44 *, Mat44 *, float);
extern void func_08998CAC(Mat44 *, Mat44 *, Vec4 *);
extern void *memcpy(void *, const void *, unsigned int);
extern void func_0880970C(Actor *);
void Actor_SetRotY(Actor *s, float y)
{
    Vec4 pos;
    Mat44 matrix;
    s->rot.y = y;
    pos.x = s->pos.x;
    pos.y = s->pos.y;
    pos.z = s->pos.z;
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    func_08998D98(&matrix, &matrix, s->rot.x);
    func_08998D3C(&matrix, &matrix, s->rot.y);
    func_08998CE0(&matrix, &matrix, s->rot.z);
    func_08998CAC(&matrix, &matrix, &pos);
    memcpy(((Mat44 *)&s->right), &matrix, sizeof(matrix));
    func_0880970C(s);
}
