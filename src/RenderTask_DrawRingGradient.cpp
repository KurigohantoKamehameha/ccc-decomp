#include "game/vec.h"
#include "game/mob_layout.h"

extern "C" {
typedef union K {
    int i;

    struct {
        unsigned char r, g, b, a;
    } c;
} K;

typedef struct C {
    float radius;
    float radius2;
    int segments;
    K color1;
    K color2;
} C;

typedef struct B {
    char p0[4];
    int frame;
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    C *data;
    char p20[0x78];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];

    union {
        int i;

        struct {
            char p[3];
            unsigned char on;
        } b;
    } color;

    char p188[0x18];
    Mat4A matrix;
} B;

void *memcpy(void *, const void *, unsigned int);
void RenderTask_ApplyCamera(Mat4A *, B *);
int Gfx_DrawRingGradient(float, float, float, float, float, float, int, int, int, int, int, int, int);

int RenderTask_DrawRingGradient(MobLayout *mobLayout, B *b)
{
    C *c = b->data;
    int r = 1;
    if (b->color.b.on) {
        K k0, k1;
        Mat4A m;
        memcpy(&m, &b->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&m, b);
        k0.i = c->color1.i;
        k1.i = c->color2.i;
        k0.c.a = c->color1.c.a * (float)b->color.b.on / 255.0f;
        k1.c.a = c->color2.c.a * (float)b->color.b.on / 255.0f;
        Gfx_DrawRingGradient(m.m[12], m.m[13], b->baseScaleX, b->baseScaleY, c->radius, c->radius2, c->segments, k0.i,
            k1.i, b->blend, b->frame, mobLayout->layer, b->priority);
    }
    return r;
}
}
