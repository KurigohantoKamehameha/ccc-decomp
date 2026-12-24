struct Rc { int x, y, w, h; };
void GfxCmd_PushScissor(struct Rc *, int, int, float, float);
void Gfx_PushScissorRect(int a, int b, float x, float y, float h, float w)
{
    struct Rc r;
    r.x = 0;
    r.y = 0;
    r.w = (int)w;
    r.h = (int)h;
    GfxCmd_PushScissor(&r, a, b, x, y);
}
