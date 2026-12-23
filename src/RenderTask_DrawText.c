#include "game/vec.h"

typedef struct B { char p0[8]; int f8; char pC[4]; int f10; char p14[8]; const char *f1C; char p20[0x78]; float f98; char p9C[0x18]; float fB4; char pB8[0xCC]; union { int i; struct { char p[3]; unsigned char on; } b; } f184; char p188[0x18]; Mat4 m1A0; } B;
typedef struct A { char p[0xD0]; int fD0; } A;
void *memcpy(void *, const void *, unsigned int);
void RenderTask_ApplyCamera(Mat4 *, B *);
void Text_Draw(float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);
int RenderTask_DrawText(A *a, B *b)
{
    int r = 1;
    if (b->f184.b.on) {
        Mat4 m;
        memcpy(&m, &b->m1A0, sizeof(Mat4));
        RenderTask_ApplyCamera(&m, b);
        Text_Draw(m.m[12], m.m[13], b->f98, b->fB4, -1, -1, b->f1C, 0, b->f184.i, b->f8, 0x200000, a->fD0, b->f10, 0, 0);
    }
    return r;
}
