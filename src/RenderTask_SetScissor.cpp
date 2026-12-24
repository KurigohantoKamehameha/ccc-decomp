#include "game/rect.h"
#include "game/mob_layout.h"
#include "game/gfx_cmd_funcs.h"
#include "game/render_task_funcs.h"

extern "C" {
typedef struct Item {
    char pad0[0x10];
    int priority;
    char pad14[0x1C - 0x14];
    Rect *rect;
    char pad20[0x38 - 0x20];
    float baseX;
    char pad3C[0x58 - 0x3C];
    float baseY;
} Item;

int RenderTask_SetScissor(MobLayout *mobLayout, Item *it)
{
    Rect r;
    Rect *src = it->rect;
    r.x = src->x;
    r.y = src->y;
    r.w = src->w;
    r.h = src->h;
    float x = it->baseX;
    float y = it->baseY;
    GfxCmd_PushScissor(&r, mobLayout->layer, it->priority, x, y);
    return 1;
}
}
