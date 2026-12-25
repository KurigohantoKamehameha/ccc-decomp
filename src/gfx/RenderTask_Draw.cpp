#include "game/layout_camera.h"
#include "game/render_task.h"
#include "game/dialog_box_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_vertex.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_task_funcs.h"
#include "game/name_plate_globals.h"
#include "game/rect.h"
#include "game/render_task_funcs.h"
#include "game/script_state.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/text_task_funcs.h"
#include "game/texture.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Gfx_DrawTiledImage(TexColorVertex *, int, int, int, int, int, float, float);
void Gfx_DrawPoly(TexColorVertex *, int, int, int, int, int, float, float);
extern int (*g_RenderTaskDrawers[1])(MobLayout *, RenderTask *);
}

void RenderTask_Draw(MobLayout *mobLayout, RenderTask *element)
{
    int r = 0;
    if (element->type != -1)
        r = g_RenderTaskDrawers[element->type & 0xFFFF](mobLayout, element);
    if (!r) {
        Vec4A v;
        Mat4A matrix;
        TexColorVertex verts[4];
        memcpy(&matrix, &element->matrix, 0x40);
        if (element->flags & 0x20) {
            Vec2W a, b, d, q;
            d.x = matrix.m[12] - ((LayoutCamera *)g_LayoutCamera)->pos.x;
            d.y = matrix.m[13] - ((LayoutCamera *)g_LayoutCamera)->pos.y;
            b = d;
            a = b;
            matrix.m[12] = a.x;
            matrix.m[13] = a.y;
            if (((LayoutCamera *)g_LayoutCamera)->scale != 1.0f)
                Vfpu_Mat4Mul(&matrix, (Mat4A *)&g_LayoutCameraMatrix, &matrix);
            element->position[0].base = matrix.m[12];
            element->position[1].base = matrix.m[13];
            element->position[2].base = matrix.m[14];
        }
        if (element->color.current.a && !(element->flags & 4)) {
            TexRef *texRef = TexBank_GetImage(element->frame);
            if (texRef) {
                int i;
                v.x = -(float)texRef->halfWidth;
                v.y = -(float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[0].x = v.x;
                verts[0].y = v.y;
                verts[0].z = v.z;
                v.x = (float)texRef->halfWidth;
                v.y = -(float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[1].x = v.x;
                verts[1].y = v.y;
                verts[1].z = v.z;
                v.x = -(float)texRef->halfWidth;
                v.y = (float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[2].x = v.x;
                verts[2].y = v.y;
                verts[2].z = v.z;
                v.x = (float)texRef->halfWidth;
                v.y = (float)texRef->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &matrix, &v);
                verts[3].x = v.x;
                verts[3].y = v.y;
                verts[3].z = v.z;
                for (i = 0; i < 4; i++)
                    verts[i].color = element->color.current.word;
                verts[0].u = 0.0f;
                verts[0].v = 0.0f;
                verts[1].u = texRef->width;
                verts[1].v = 0.0f;
                verts[2].u = 0.0f;
                verts[2].v = texRef->height;
                verts[3].u = texRef->width;
                verts[3].v = texRef->height;
                if (texRef->texture && (texRef->texture->image->flags & 1))
                    Gfx_DrawTiledImage(verts, element->blend, element->flip, element->frame, mobLayout->layer,
                        element->priority, 0.0f, 0.0f);
                else
                    Gfx_DrawPoly(verts, element->blend, element->flip, element->frame, mobLayout->layer,
                        element->priority, 0.0f, 0.0f);
            }
        }
    }
}
