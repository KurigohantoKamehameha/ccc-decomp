#include "game/vec.h"

typedef struct C { float f0; float f4; int f8; } C;
typedef struct B { char p0[4]; int f4; int f8; char pC[4]; int f10; char p14[8]; C *f1C; char p20[0x78]; float f98; char p9C[0x18]; float fB4; char pB8[0xCC]; union { int i; struct { char p[3]; unsigned char on; } b; } f184; char p188[0x18]; Mat4 m1A0; } B;
typedef struct A { char p[0xD0]; int fD0; } A;
void *memcpy(void *, const void *, unsigned int);
void RenderTask_ApplyCamera(Mat4 *, B *);
void func_088E8388(float, float, float, float, float, float, int, int, int, int, int, int);
int RenderTask_DrawShape5(A *a, B *b)
{
    C *c = b->f1C;
    int r = 1;
    if (b->f184.b.on) {
        Mat4 m;
        memcpy(&m, &b->m1A0, sizeof(Mat4));
        RenderTask_ApplyCamera(&m, b);
        func_088E8388(m.m[12], m.m[13], b->f98, b->fB4, c->f0, c->f4, c->f8, b->f184.i, b->f8, b->f4, a->fD0, b->f10);
    }
    return r;
}
