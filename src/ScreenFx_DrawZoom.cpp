#include "game/rect.h"
#include "game/screen_buffers.h"

extern "C" {
void sceGuSetStatus(int state, int on);
void sceGuBlendFunc(int op, int src, int dst, int srcfix, int dstfix);
void sceGuColor(int color);
void ScreenFx_DrawRect(int dst, int dstw, int src, int srcw, Rect *to, Rect *from);

void ScreenFx_DrawZoom(ScreenBuffers *screenBuffers, int alpha, float scale)
{
    Rect from;
    Rect to;
    int a;
    float hw;
    float hh;
    sceGuSetStatus(9, 1);
    sceGuSetStatus(4, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    a = alpha < 0 ? 0 : (alpha > 0xFF ? 0xFF : alpha);
    sceGuColor((a << 24) | 0xFFFFFF);
    hw = scale * 240.0f;
    hh = scale * 136.0f;
    from.x = 0;
    from.y = 0;
    from.w = 0x1E0;
    from.h = 0x110;
    to.x = 240.0f - hw;
    to.y = 136.0f - hh;
    to.w = hw + 240.0f;
    to.h = hh + 136.0f;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->shownOffset, 0x200, &to, &from);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(4, 0);
}
}
