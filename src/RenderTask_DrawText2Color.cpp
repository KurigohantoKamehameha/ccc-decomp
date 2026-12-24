#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/render_task_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
typedef union C {
    unsigned int u;

    struct {
        char p[3];
        unsigned char a;
    } b;
} C;

typedef struct B {
    char p0[8];
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    const char *data;
    char p20[4];
    C c24;
    C c28;
    char p2C[0x6C];
    float baseScaleX;
    char p9C[0x18];
    float baseScaleY;
    char pB8[0xCC];
    C color;
    char p188[0x18];
    Mat4A matrix;
} B;

void RenderTask_ApplyCamera(Mat4A *, B *);
void Text_DrawTwoColor(float, float, float, float, int, int, const char *, int, unsigned int, unsigned int, int,
    unsigned int, int, int, int, int);

int RenderTask_DrawText2Color(MobLayout *mobLayout, void *b)
{
    int r = 1;
    if (((B *)b)->color.b.a) {
        C c1, c2;
        Mat4A m;
        memcpy(&m, &((B *)b)->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&m, (B *)b);
        c1.u = ((B *)b)->c24.u;
        c2.u = ((B *)b)->c28.u;
        c1.b.a = ((B *)b)->color.b.a;
        c2.b.a = ((B *)b)->color.b.a;
        Text_DrawTwoColor(m.m[12], m.m[13], ((B *)b)->baseScaleX, ((B *)b)->baseScaleY, -1, -1, ((B *)b)->data, 0, c1.u, c2.u, ((B *)b)->blend,
            0x200000, mobLayout->layer, ((B *)b)->priority, 0, 0);
    }
    return r;
}
}
