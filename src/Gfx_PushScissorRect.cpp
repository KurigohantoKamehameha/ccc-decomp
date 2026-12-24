extern "C" {
struct Rc {
    int x, y, w, h;
};

void GfxCmd_PushScissor(struct Rc *, int, int, float, float);

void Gfx_PushScissorRect(int layer, int pri, float dx, float dy, float h, float w)
{
    struct Rc r;
    r.x = 0;
    r.y = 0;
    r.w = (int)w;
    r.h = (int)h;
    GfxCmd_PushScissor(&r, layer, pri, dx, dy);
}
}
