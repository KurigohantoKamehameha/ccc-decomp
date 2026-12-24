#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/mob_layout.h"

typedef struct Item {
    int f0;
    int tex;
    int a;
    int b;
    int pri;
    char p14[0x10];
    int w;
    int h;
    char p2C[0x158];

    union {
        int color;
        unsigned char c[4];
    } k;

    char p188[0x18];
    Mat4A m;
} Item;

extern "C" {
extern int g_DialogTextLayer;
void *memcpy(void *, const void *, unsigned int);
void RenderTask_ApplyCamera(Mat4A *, Item *);
void Vfpu_Mat4TransformVec4(Vec4A *, Mat4A *, Vec4A *);
int Gfx_DrawPoly(TexColorVertex *, int, int, int, int, int, float, float);
}

static __inline void Draw(MobLayout *o, Item *e, TexColorVertex *v)
{
    if (g_DialogTextLayer < 0)
        Gfx_DrawPoly(v, e->a, e->b, e->tex, o->layer, e->pri, 0.0f, 0.0f);
    else
        Gfx_DrawPoly(v, e->a, e->b, e->tex, g_DialogTextLayer, e->pri, 0.0f, 0.0f);
}

extern "C" int RenderTask_DrawImage(MobLayout *mobLayout, Item *e)
{
    Vec4A p;
    Mat4A m;
    TexColorVertex vt[4];
    int r = 1;
    int i, j;
    if (e->k.c[3]) {
        memcpy(&m, &e->m, sizeof(Mat4A));
        RenderTask_ApplyCamera(&m, e);
        if (e->tex == 0x10003) {
            float step = 17.066668f;
            vt[0].z = 0.0f;
            vt[1].z = 0.0f;
            vt[2].z = 0.0f;
            vt[3].z = 0.0f;
            for (i = 0; i < 4; i++)
                vt[i].color = e->k.color;
            for (i = 0; i < 15; i++) {
                float x = (float)(i * 32);
                vt[0].x = x;
                vt[0].y = 0.0f;
                vt[1].x = vt[0].x + 32.0f;
                vt[1].y = 0.0f;
                vt[2].x = x;
                vt[2].y = 272.0f;
                vt[3].x = vt[2].x + 32.0f;
                vt[3].y = 272.0f;
                float u = (float)i * step;
                vt[0].u = u;
                vt[0].v = 0.0f;
                vt[1].u = vt[0].u + step;
                vt[1].v = 0.0f;
                vt[2].u = u;
                vt[2].v = 128.0f;
                vt[3].u = vt[2].u + step;
                vt[3].v = 128.0f;
                Draw(mobLayout, e, vt);
            }
        } else {
            float w = (float)(e->w >> 1);
            float h = (float)(e->h >> 1);
            p.x = -w;
            p.y = -h;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4TransformVec4(&p, &m, &p);
            vt[0].x = p.x;
            vt[0].y = p.y;
            vt[0].z = p.z;
            p.x = w;
            p.y = -h;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4TransformVec4(&p, &m, &p);
            vt[1].x = p.x;
            vt[1].y = p.y;
            vt[1].z = p.z;
            p.x = -w;
            p.y = h;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4TransformVec4(&p, &m, &p);
            vt[2].x = p.x;
            vt[2].y = p.y;
            vt[2].z = p.z;
            p.x = w;
            p.y = h;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4TransformVec4(&p, &m, &p);
            vt[3].x = p.x;
            vt[3].y = p.y;
            vt[3].z = p.z;
            for (i = 0; i < 4; i++)
                vt[i].color = e->k.color;
            vt[0].u = 0.0f;
            vt[0].v = 0.0f;
            vt[1].u = 480.0f;
            vt[1].v = 0.0f;
            vt[2].u = 0.0f;
            vt[2].v = 272.0f;
            vt[3].u = 480.0f;
            vt[3].v = 272.0f;
            Draw(mobLayout, e, vt);
        }
    }
    return r;
}
