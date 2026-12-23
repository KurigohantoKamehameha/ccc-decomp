#include "game/vec.h"

extern "C" {
struct Obj { char p[0xDC]; void (*fn)(void); int fE0; void *owner; };
Obj *func_089566C4(int, int);
void func_088FCF98(void *, int, Mat44 *);
void Vfpu_Mat4Identity(Mat44 *);
void func_08954C50(Obj *, Mat44 *);
void FieldEffect_FollowActor(void);
void func_088085CC(char *s)
{
    Obj *o = func_089566C4(0x22C5000, 1);
    if (o) {
        Mat44 a, b;
        func_088FCF98(s + 0x3F0, 0, &b);
        Vfpu_Mat4Identity(&a);
        a.m[3][0] -= b.m[3][0];
        a.m[3][1] -= b.m[3][1];
        a.m[3][2] -= b.m[3][2];
        func_08954C50(o, &a);
        o->fn = FieldEffect_FollowActor;
        o->owner = s;
    }
}
}
