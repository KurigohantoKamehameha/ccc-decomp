#include "game/tex_ref.h"
#include "game/render_task.h"
#include "game/mob_layout.h"
#include "game/render_task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/layout_funcs.h"
#include "game/name_plate_globals.h"

struct Entry88 {
    char pad0[0xC];
    int flip;
    int priority;
    char pad14[0x170];

    union {
        int color;

        struct {
            unsigned char r, g, b, a;
        } c;
    } u;

    char pad188[0x48];
    float matrixX;
    float matrixY;
    char pad1D8[8];
};

extern "C" {
void Gfx_DrawSprite(float, float, float, float, float, int, int, int, int, int, int);
}

int RenderTask_DrawPortrait(void *a0, RenderTask *info)
{
    if (info->frame != -1) {
        MobLayout *res = (MobLayout *)LayoutRes_Get(0x20, 1);
        Entry88 *e = &((Entry88 *)res->parts)[((int)info->param)];
        if (e->u.c.a) {
            int hi = info->frame >> 16;
            int lo = info->frame & 0xFFFF;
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
            TexRef *img = TexBank_GetImage(bg << 16);
            if (img) {
                if (g_NamePlateLayer < 0)
                    Gfx_DrawSprite(e->matrixX + (float)img->halfWidth, e->matrixY + (float)img->halfHeight, 1.0f, 1.0f,
                        0.0f, e->u.color, info->blend, e->flip, bg << 16, 0, e->priority + 5);
                else
                    Gfx_DrawSprite(e->matrixX + (float)img->halfWidth, e->matrixY + (float)img->halfHeight, 1.0f, 1.0f,
                        0.0f, e->u.color, info->blend, e->flip, bg << 16, g_NamePlateLayer, e->priority + 5);
            }
            img = TexBank_GetImage((hi << 16) | lo);
            if (img) {
                if (g_NamePlateLayer < 0)
                    Gfx_DrawSprite(e->matrixX + (float)img->halfWidth, e->matrixY + (float)img->halfHeight, 1.0f, 1.0f,
                        0.0f, e->u.color, info->blend, e->flip, (hi << 16) | lo, 0, e->priority + 5);
                else
                    Gfx_DrawSprite(e->matrixX + (float)img->halfWidth, e->matrixY + (float)img->halfHeight, 1.0f, 1.0f,
                        0.0f, e->u.color, info->blend, e->flip, (hi << 16) | lo, g_NamePlateLayer, e->priority + 5);
            }
        }
    }
    return 1;
}
