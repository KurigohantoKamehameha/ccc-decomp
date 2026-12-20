#include "game/funcs.h"
#include "game/protos.h"
typedef struct M { float m[16]; } __attribute__((aligned(16))) M;
typedef struct V { float x, y, z; int w; } V;
void func_08940710(M *);
M *func_089407B4(M *);
void sceGuSetMatrix(int, M *);
void func_08940928(float *);
void func_08940948(float *);
void sceVfpuOrthoMatrix(M *, float, float, float, float, float, float);
void func_089994E4(M *, V *, V *, V *);
void func_08956238(int mode)
{
    if (mode == 0) {
        M m, v;
        func_08940710(&m);
        sceGuSetMatrix(0, &m);
        sceGuSetMatrix(1, func_089407B4(&v));
    } else if (mode == 1) {
        M p;
        float n = 0.0f, f = 0.0f;
        M v;
        V eye, at, up;
        Vfpu_Mat4Identity(&p);
        func_08940928(&n);
        func_08940948(&f);
        sceVfpuOrthoMatrix(&p, 0.0f, 480.0f, 0.0f, 272.0f, n + -500.0f, f + 500.0f);
        sceGuSetMatrix(0, &p);
        Vfpu_Mat4Identity(&v);
        eye.x = 0.0f; eye.y = 0.0f; eye.z = 0.0f; eye.w = 0;
        at.x = 0.0f; at.y = 0.0f; at.z = 1.0f; at.w = 0;
        up.x = 0.0f; up.y = 1.0f; up.z = 0.0f; up.w = 0;
        func_089994E4(&v, &at, &eye, &up);
        sceGuSetMatrix(1, &v);
    }
}
