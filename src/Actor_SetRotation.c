#include "game/funcs.h"
#include "game/protos.h"
typedef struct { float x,y,z,w; } Vec;
typedef struct { float m[4][4]; } Mat;
typedef struct { char pad[0x1E0]; Mat matrix; char gap220[0x1F0]; Vec previous; char gap420[0x610]; Vec angle; } State;
extern void func_08998D98(Mat *, Mat *, float);
extern void func_08998D3C(Mat *, Mat *, float);
extern void func_08998CE0(Mat *, Mat *, float);
extern void func_08998CAC(Mat *, Mat *, Vec *);
extern void *memcpy(void *, const void *, unsigned int);
extern void func_0880970C(State *);
void Actor_SetRotation(State *s, const Vec *angle)
{
    Vec pos;
    Mat matrix;
    s->angle.x = angle->x;
    s->angle.y = angle->y;
    s->angle.z = angle->z;
    Vec *current = &s->angle;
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
