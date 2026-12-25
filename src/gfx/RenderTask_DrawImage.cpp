#include "game/render_task.h"
#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/render_task_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/dialog_globals.h"

static __inline void Draw(MobLayout *layout, RenderTask *item, TexColorVertex *vertex)
{
    if (g_DialogTextLayer < 0)
        Gfx_DrawPoly(vertex, item->blend, item->flip, item->frame, layout->layer, item->priority, 0.0f, 0.0f);
    else
        Gfx_DrawPoly(vertex, item->blend, item->flip, item->frame, g_DialogTextLayer, item->priority, 0.0f, 0.0f);
}

int RenderTask_DrawImage(MobLayout *mobLayout, RenderTask *item)
{
    Vec4A point;
    Mat4A matrix;
    TexColorVertex verts[4];
    int r = 1;
    int i, j;
    if (item->color.current.a) {
        memcpy(&matrix, &item->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, item);
        if (item->frame == 0x10003) {
            float step = 17.066668f;
            verts[0].z = 0.0f;
            verts[1].z = 0.0f;
            verts[2].z = 0.0f;
            verts[3].z = 0.0f;
            for (i = 0; i < 4; i++)
                verts[i].color = item->color.current.word;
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
            float halfWidth = (float)((int)item->param >> 1);
            float halfHeight = (float)(item->param2 >> 1);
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
                verts[i].color = item->color.current.word;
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
