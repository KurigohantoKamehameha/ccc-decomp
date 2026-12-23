typedef struct Rect { int x; int y; int w; int h; } Rect;
typedef struct Buffers { int a; int b; } Buffers;
void sceGuDisable(int state, int on);
void sceGuBlendFunc(int op, int src, int dst, int srcfix, int dstfix);
void func_08996FA8(int color);
void ScreenFx_DrawRect(int dst, int dstw, int src, int srcw, Rect *to, Rect *from);
void ScreenFx_DrawZoom(Buffers *b, int alpha, float scale)
{
    Rect from;
    Rect to;
    int a;
    float hw;
    float hh;
    sceGuDisable(9, 1);
    sceGuDisable(4, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    a = alpha < 0 ? 0 : (alpha > 0xFF ? 0xFF : alpha);
    func_08996FA8((a << 24) | 0xFFFFFF);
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
    ScreenFx_DrawRect(b->b, 0x200, b->a, 0x200, &to, &from);
    sceGuDisable(9, 0);
    sceGuDisable(4, 0);
}
