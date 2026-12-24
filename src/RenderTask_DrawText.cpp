#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/render_task_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
typedef struct B {
    char p0[8];
    int blend;
    char pC[4];
    int priority;
    char p14[8];
    const char *data;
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
void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

int RenderTask_DrawText(MobLayout *mobLayout, void *b)
{
    int r = 1;
    if (((B *)b)->color.b.on) {
        Mat4 m;
        memcpy(&m, &((B *)b)->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera(&m, (B *)b);
        Text_Draw(m.m[12], m.m[13], ((B *)b)->baseScaleX, ((B *)b)->baseScaleY, -1, -1, ((B *)b)->data, 0, ((B *)b)->color.i, ((B *)b)->blend, 0x200000,
            mobLayout->layer, ((B *)b)->priority, 0, 0);
    }
    return r;
}
}
