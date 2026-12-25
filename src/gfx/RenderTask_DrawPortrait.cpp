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
void Gfx_DrawSprite(float, float, float, float, float, int, int, int, int, int, int);
}

int RenderTask_DrawPortrait(void *a0, RenderTask *renderTask)
{
    if (renderTask->frame != -1) {
        MobLayout *res = (MobLayout *)LayoutRes_Get(0x20, 1);
        RenderTask *part = &((RenderTask *)res->parts)[(int)renderTask->param];
        if (part->color.current.a) {
            int hi = renderTask->frame >> 16;
            int lo = renderTask->frame & 0xFFFF;
            int bg = hi;
            switch (hi) {
            case 0x87:
                bg = 0x5A;
                break;
            case 0x88:
                bg = 0x5B;
                break;
            case 0x89:
                bg = 0x5C;
                break;
            case 0x8A:
                bg = 0x7F;
                break;
            case 0x8B:
                bg = 0x50;
                break;
            case 0x8C:
                bg = 0x51;
                break;
            case 0x8D:
                bg = 0x82;
                break;
            case 0x8E:
                bg = 0x69;
                break;
            case 0x8F:
                bg = 0x52;
                break;
            case 0x90:
                bg = 0x81;
                break;
            case 0x91:
                bg = 0x7C;
                break;
            case 0x92:
                bg = 0x72;
                break;
            case 0x93:
                bg = 0x7B;
                break;
            }
            TexRef *texRef = TexBank_GetImage(bg << 16);
            if (texRef) {
                if (g_NamePlateLayer < 0)
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, bg << 16, 0, part->priority + 5);
                else
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, bg << 16, g_NamePlateLayer, part->priority + 5);
            }
            texRef = TexBank_GetImage((hi << 16) | lo);
            if (texRef) {
                if (g_NamePlateLayer < 0)
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, (hi << 16) | lo, 0, part->priority + 5);
                else
                    Gfx_DrawSprite(part->matrix.m[12] + (float)texRef->halfWidth,
                        part->matrix.m[13] + (float)texRef->halfHeight, 1.0f, 1.0f, 0.0f, part->color.current.word,
                        renderTask->blend, part->flip, (hi << 16) | lo, g_NamePlateLayer, part->priority + 5);
            }
        }
    }
    return 1;
}
