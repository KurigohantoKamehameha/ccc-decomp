#include "game/rect.h"
typedef struct Buffers { int f0; int a; int b; } Buffers;
void sceGuDisable(int state, int on);
void sceGuBlendFunc(int op, int src, int dst, int srcfix, int dstfix);
void func_08996FA8(int color);
void ScreenFx_DrawToBuffer(int dst, int dstw, int src, int srcw, int x, int y);
void ScreenFx_DrawRect(int dst, int dstw, int src, int srcw, Rect *to, Rect *from);
void ScreenFx_DrawShifted(Buffers *b, int dx, int dy)
{
    Rect from;
    Rect to;
    sceGuDisable(9, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    func_08996FA8(-1);
    ScreenFx_DrawToBuffer(b->b, 0x100, b->a, 0x200, 0, 0);
    func_08996FA8(0x80FFFFFF);
    sceGuDisable(4, 1);
    from.x = 0;
    from.y = 0;
    from.w = 0x1E0;
    from.h = 0x110;
    to.x = dx;
    to.y = dy;
    to.w = dx + 0x1E0;
    to.h = dy + 0x110;
    ScreenFx_DrawRect(b->a, 0x200, b->b, 0x100, &to, &from);
    to.x = -dx;
    to.y = -dy;
    to.w = 0x1E0 - dx;
    to.h = 0x110 - dy;
    ScreenFx_DrawRect(b->a, 0x200, b->b, 0x100, &to, &from);
    func_08996FA8(0x40FFFFFF);
    to.x = dx * 2;
    to.y = dy * 2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect(b->a, 0x200, b->b, 0x100, &to, &from);
    to.x = dx * -2;
    to.y = dy * -2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect(b->a, 0x200, b->b, 0x100, &to, &from);
    sceGuDisable(9, 0);
    sceGuDisable(4, 0);
}
