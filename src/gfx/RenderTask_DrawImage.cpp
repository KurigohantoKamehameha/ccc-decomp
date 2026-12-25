#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/render_task_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/dialog_globals.h"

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
void RenderTask_ApplyCamera(Mat4A *, Item *);
}

static __inline void Draw(MobLayout *layout, Item *item, TexColorVertex *vertex)
{
    if (g_DialogTextLayer < 0)
        Gfx_DrawPoly(vertex, item->a, item->b, item->tex, layout->layer, item->pri, 0.0f, 0.0f);
    else
        Gfx_DrawPoly(vertex, item->a, item->b, item->tex, g_DialogTextLayer, item->pri, 0.0f, 0.0f);
}

int RenderTask_DrawImage(MobLayout *mobLayout, Item *item)
{
    Vec4A point;
    Mat4A matrix;
    TexColorVertex verts[4];
    int r = 1;
    int i, j;
    if (item->k.c[3]) {
        memcpy(&matrix, &item->m, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, item);
        if (item->tex == 0x10003) {
            float step = 17.066668f;
            verts[0].z = 0.0f;
            verts[1].z = 0.0f;
            verts[2].z = 0.0f;
            verts[3].z = 0.0f;
            for (i = 0; i < 4; i++)
                verts[i].color = item->k.color;
            for (i = 0; i < 15; i++) {
                float x = (float)(i * 32);
                verts[0].x = x;
                verts[0].y = 0.0f;
                verts[1].x = verts[0].x + 32.0f;
                verts[1].y = 0.0f;
                verts[2].x = x;
                verts[2].y = 272.0f;
                verts[3].x = verts[2].x + 32.0f;
                verts[3].y = 272.0f;
                float u = (float)i * step;
                verts[0].u = u;
                verts[0].v = 0.0f;
                verts[1].u = verts[0].u + step;
                verts[1].v = 0.0f;
                verts[2].u = u;
                verts[2].v = 128.0f;
                verts[3].u = verts[2].u + step;
                verts[3].v = 128.0f;
                Draw(mobLayout, item, verts);
            }
        } else {
            float halfWidth = (float)(item->w >> 1);
            float halfHeight = (float)(item->h >> 1);
            point.x = -halfWidth;
            point.y = -halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[0].x = point.x;
            verts[0].y = point.y;
            verts[0].z = point.z;
            point.x = halfWidth;
            point.y = -halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[1].x = point.x;
            verts[1].y = point.y;
            verts[1].z = point.z;
            point.x = -halfWidth;
            point.y = halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[2].x = point.x;
            verts[2].y = point.y;
            verts[2].z = point.z;
            point.x = halfWidth;
            point.y = halfHeight;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4TransformVec4(&point, &matrix, &point);
            verts[3].x = point.x;
            verts[3].y = point.y;
            verts[3].z = point.z;
            for (i = 0; i < 4; i++)
                verts[i].color = item->k.color;
            verts[0].u = 0.0f;
            verts[0].v = 0.0f;
            verts[1].u = 480.0f;
            verts[1].v = 0.0f;
            verts[2].u = 0.0f;
            verts[2].v = 272.0f;
            verts[3].u = 480.0f;
            verts[3].v = 272.0f;
            Draw(mobLayout, item, verts);
        }
    }
    return r;
}
