#include "game/vec.h"

typedef struct { char pad[0x1E0]; Mat44 matrix; char gap[0x810]; float x,y,z; } State;
extern void Vfpu_Mat4Identity(Mat44 *);
extern void func_08998D98(Mat44 *, Mat44 *, float);
extern void func_08998D3C(Mat44 *, Mat44 *, float);
extern void func_08998CE0(Mat44 *, Mat44 *, float);
extern void func_08998CAC(Mat44 *, Mat44 *, Vec4 *);
extern void *memcpy(void *, const void *, unsigned int);
extern void func_0880970C(State *);
void Actor_SetRotY(State *s, float y)
{
    Vec4 pos;
    Mat44 matrix;
    s->y = y;
    pos.x = s->matrix.m[3][0];
    pos.y = s->matrix.m[3][1];
    pos.z = s->matrix.m[3][2];
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    func_08998D98(&matrix, &matrix, s->x);
    func_08998D3C(&matrix, &matrix, s->y);
    func_08998CE0(&matrix, &matrix, s->z);
    func_08998CAC(&matrix, &matrix, &pos);
    memcpy(&s->matrix, &matrix, sizeof(matrix));
    func_0880970C(s);
}
