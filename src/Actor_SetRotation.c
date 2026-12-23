#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct { char pad[0x1E0]; Mat44 matrix; char gap220[0x1F0]; Vec4 previous; char gap420[0x610]; Vec4 angle; } State;
extern void func_08998D98(Mat44 *, Mat44 *, float);
extern void func_08998D3C(Mat44 *, Mat44 *, float);
extern void func_08998CE0(Mat44 *, Mat44 *, float);
extern void func_08998CAC(Mat44 *, Mat44 *, Vec4 *);
extern void *memcpy(void *, const void *, unsigned int);
extern void func_0880970C(State *);
void Actor_SetRotation(State *s, const Vec4 *angle)
{
    Vec4 pos;
    Mat44 matrix;
    s->angle.x = angle->x;
    s->angle.y = angle->y;
    s->angle.z = angle->z;
    Vec4 *current = &s->angle;
    s->previous.x = current->x;
    s->previous.y = current->y;
    s->previous.z = current->z;
    pos.x = s->matrix.m[3][0];
    pos.y = s->matrix.m[3][1];
    pos.z = s->matrix.m[3][2];
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    func_08998D98(&matrix, &matrix, s->angle.x);
    func_08998D3C(&matrix, &matrix, s->angle.y);
    func_08998CE0(&matrix, &matrix, s->angle.z);
    func_08998CAC(&matrix, &matrix, &pos);
    memcpy(&s->matrix, &matrix, sizeof(matrix));
    func_0880970C(s);
}
