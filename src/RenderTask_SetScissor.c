typedef struct Rect { int x; int y; int w; int h; } Rect;
typedef struct Item { char pad0[0x10]; int f10; char pad14[0x1C - 0x14]; Rect *rect; char pad20[0x38 - 0x20]; float f38; char pad3C[0x58 - 0x3C]; float f58; } Item;
typedef struct View { char pad0[0xD0]; int fD0; } View;
void GfxCmd_PushScissor(Rect *r, int a, int b, float x, float y);
int RenderTask_SetScissor(View *v, Item *it)
{
    Rect r;
    Rect *src = it->rect;
    r.x = src->x;
    r.y = src->y;
    r.w = src->w;
    r.h = src->h;
    float x = it->f38;
    float y = it->f58;
    GfxCmd_PushScissor(&r, v->fD0, it->f10, x, y);
    return 1;
}
