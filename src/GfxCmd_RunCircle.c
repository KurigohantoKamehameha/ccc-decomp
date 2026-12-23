#include "game/gfx_vertex.h"
typedef struct O { char p[8]; float f8, fC, f10, f14, f18; int f1C; int f20; int f24; unsigned int f28; unsigned int f2C; } O;
TexColorVertex *sceGuGetMemory(int);
int Gfx_UseTexture(int);
void Gfx_BindTexture(int, int, int);
void func_0899699C(int);
void sceGuDrawArray(int, int, int, void *, void *);
void sceGuEnable(int);
float func_08988E4C(float);
float func_08988F74(float);
int GfxCmd_RunCircle(O *o) {
    TexColorVertex *v = sceGuGetMemory((o->f1C + 2) * sizeof(TexColorVertex));
    int t;
    float da, theta;
    int i;
    TexColorVertex *p;
    v[0].color = o->f28;
    t = Gfx_UseTexture(o->f20);
    Gfx_BindTexture(t, o->f24, o->f20);
    if (!t) func_0899699C(9);
    v[0].x = o->f8;
    v[0].y = o->fC;
    v[0].z = 0.0f;
    theta = 0.0f;
    da = 6.2831855f / (float)o->f1C;
    for (i = 0; i < o->f1C + 1; i++) {
        v[i + 1].x = func_08988E4C(theta) * o->f18 * o->f10;
        v[i + 1].y = func_08988F74(theta) * o->f18 * o->f14;
        v[i + 1].z = 0.0f;
        v[i + 1].x += o->f8;
        theta += da;
        v[i + 1].y += o->fC;
        v[i + 1].color = o->f2C;
    }
    sceGuDrawArray(5, 0x80019F, o->f1C + 2, 0, v);
    if (!t) sceGuEnable(9);
    return 1;
}
