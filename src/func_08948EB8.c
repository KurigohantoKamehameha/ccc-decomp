#include "game/vec.h"

typedef struct Obj { char pad0[0x30]; float x; float y; float z; } Obj;
void func_089407B4(Mat4 *m);
void func_08998788(Vec4 *v, float x, float y, float z);
void func_08946EA0(Vec4 *out, Vec4 *in, Mat4 *m);
int func_08948EB8(int a, int b, Obj *o, float *depth)
{
    Vec4 v;
    Mat4 m;
    func_089407B4(&m);
    func_08998788(&v, o->x, o->y, o->z);
    func_08946EA0(&v, &v, &m);
    if (depth != 0)
        *depth = v.z;
    return 1;
}
