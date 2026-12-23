#include "game/vec.h"

typedef union C { unsigned int u; struct { char p[3]; unsigned char a; } b; } C;
typedef struct B { char p0[8]; int f8; char pC[4]; int f10; char p14[8]; const char *f1C; char p20[4]; C c24; C c28; char p2C[0x6C]; float f98; char p9C[0x18]; float fB4; char pB8[0xCC]; C f184; char p188[0x18]; Mat4A m1A0; } B;
typedef struct A { char p[0xD0]; int fD0; } A;
void *memcpy(void *, const void *, unsigned int);
void RenderTask_ApplyCamera(Mat4A *, B *);
void Text_DrawTwoColor(float, float, float, float, int, int, const char *, int, unsigned int, unsigned int, int, unsigned int, int, int, int, int);
int RenderTask_DrawText2Color(A *a, B *b)
{
    int r = 1;
    if (b->f184.b.a) {
        C c1, c2;
        Mat4A m;
        memcpy(&m, &b->m1A0, sizeof(Mat4A));
        RenderTask_ApplyCamera(&m, b);
        c1.u = b->c24.u;
        c2.u = b->c28.u;
        c1.b.a = b->f184.b.a;
        c2.b.a = b->f184.b.a;
        Text_DrawTwoColor(m.m[12], m.m[13], b->f98, b->fB4, -1, -1, b->f1C, 0, c1.u, c2.u, b->f8, 0x200000, a->fD0, b->f10, 0, 0);
    }
    return r;
}
