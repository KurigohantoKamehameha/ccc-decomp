#include "game/funcs.h"
#include "game/protos.h"
typedef struct Mat4 { float m[16]; } Mat4;
typedef struct Mdl { char pad[0xEC]; int bone; char *skel; } Mdl;
extern void func_088FCF98(void *, int, Mat4 *);
extern float *func_08919E04(float *, float, float, float, float, float, float, float, float,
                            float, float, float, float, float, float, float, float);
extern void func_089196B0(Mat4 *);
extern void func_08954C50(Mdl *, Mat4 *);
int func_0895AD0C(Mdl *o)
{
    Mat4 m;
    Vfpu_Mat4Identity(&m);
    if (o) {
        Mat4 r;
        func_088FCF98(o->skel + 0x3F0, o->bone, &m);
        func_08919E04(r.m, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7],
                      m.m[8], m.m[9], m.m[10], m.m[11], m.m[12], m.m[13], m.m[14], m.m[15]);
        func_089196B0(&r);
        {
            Mat4 *q = &r;
            m = *q;
        }
    }
    func_08954C50(o, &m);
    return 1;
}
