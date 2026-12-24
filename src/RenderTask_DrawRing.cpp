#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/render_task_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
typedef struct C {
    float radius;
    float radius2;
    int segments;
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
    Mat4 matrix;
} B;

void RenderTask_ApplyCamera(Mat4 *, B *);
void Gfx_DrawRing(float, float, float, float, float, float, int, int, int, int, int, int);

int RenderTask_DrawRing(MobLayout *mobLayout, void *b)
{
    C *c = ((B *)b)->data;
    int r = 1;
    if (((B *)b)->color.b.on) {
        Mat4 m;
        memcpy(&m, &((B *)b)->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera(&m, (B *)b);
        Gfx_DrawRing(m.m[12], m.m[13], ((B *)b)->baseScaleX, ((B *)b)->baseScaleY, c->radius, c->radius2, c->segments, ((B *)b)->color.i,
            ((B *)b)->blend, ((B *)b)->frame, mobLayout->layer, ((B *)b)->priority);
    }
    return r;
}
}
