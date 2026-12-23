#include "game/vec.h"

typedef union K { int i; struct { unsigned char r, g, b, a; } c; } K;
typedef struct C { float f0; float f4; int f8; K fC; K f10; } C;
typedef struct B { char p0[4]; int f4; int f8; char pC[4]; int f10; char p14[8]; C *f1C; char p20[0x78]; float f98; char p9C[0x18]; float fB4; char pB8[0xCC]; union { int i; struct { char p[3]; unsigned char on; } b; } f184; char p188[0x18]; Mat4A m1A0; } B;
typedef struct A { char p[0xD0]; int fD0; } A;
void *memcpy(void *, const void *, unsigned int);
void RenderTask_ApplyCamera(Mat4A *, B *);
int Gfx_DrawRingGradient(float, float, float, float, float, float, int, int, int, int, int, int, int);
int RenderTask_DrawRingGradient(A *a, B *b)
{
    C *c = b->f1C;
    int r = 1;
    if (b->f184.b.on) {
        K k0, k1;
        Mat4A m;
        memcpy(&m, &b->m1A0, sizeof(Mat4A));
        RenderTask_ApplyCamera(&m, b);
        k0.i = c->fC.i;
        k1.i = c->f10.i;
        k0.c.a = c->fC.c.a * (float)b->f184.b.on / 255.0f;
        k1.c.a = c->f10.c.a * (float)b->f184.b.on / 255.0f;
        Gfx_DrawRingGradient(m.m[12], m.m[13], b->f98, b->fB4, c->f0, c->f4, c->f8, k0.i, k1.i, b->f8, b->f4, a->fD0, b->f10);
    }
    return r;
}
