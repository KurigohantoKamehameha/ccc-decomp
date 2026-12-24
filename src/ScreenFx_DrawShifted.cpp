#include "game/rect.h"
#include "game/screen_buffers.h"

extern "C" {
void sceGuSetStatus(int state, int on);
void sceGuBlendFunc(int op, int src, int dst, int srcfix, int dstfix);
void sceGuColor(int color);
void ScreenFx_DrawToBuffer(int dst, int dstw, int src, int srcw, int x, int y);
void ScreenFx_DrawRect(int dst, int dstw, int src, int srcw, Rect *to, Rect *from);

void ScreenFx_DrawShifted(ScreenBuffers *screenBuffers, int dx, int dy)
{
    Rect from;
    Rect to;
    sceGuSetStatus(9, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuColor(-1);
    ScreenFx_DrawToBuffer(screenBuffers->work0, 0x100, (int)screenBuffers->frame, 0x200, 0, 0);
    sceGuColor(0x80FFFFFF);
    sceGuSetStatus(4, 1);
    from.x = 0;
    from.y = 0;
    from.w = 0x1E0;
    from.h = 0x110;
    to.x = dx;
    to.y = dy;
    to.w = dx + 0x1E0;
    to.h = dy + 0x110;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    to.x = -dx;
    to.y = -dy;
    to.w = 0x1E0 - dx;
    to.h = 0x110 - dy;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    sceGuColor(0x40FFFFFF);
    to.x = dx * 2;
    to.y = dy * 2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    to.x = dx * -2;
    to.y = dy * -2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(4, 0);
}
}
