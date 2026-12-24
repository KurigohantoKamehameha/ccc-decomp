extern "C" {
struct Vert {
    unsigned short u, v;
    short x, y, z;
};

extern void *g_GuPixelFormat;
void *sceGeEdramGetAddr(void);
void sceGuTexImage(int, int, int, int, void *);
void sceGuDrawBufferList(void *, void *, int);
void sceGuScissor(int, int, int, int);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
}

extern "C" void ScreenFx_BlurInto(void *dst, int stride, int src, int sw, int ox, int oy)
{
    sceGuTexImage(0, sw, sw, sw, (char *)sceGeEdramGetAddr() + src);
    sceGuDrawBufferList(g_GuPixelFormat, dst, stride);
    sceGuScissor(0, 0, stride * 480 / 512, stride * 272 / 512);
    int step = 8;
    int sh = sw * 272 / 512;
    int x[8], y[8];
    x[0] = ox;
    y[0] = ox;
    x[1] = -ox;
    y[1] = ox;
    x[2] = ox;
    y[2] = -ox;
    x[3] = -ox;
    y[3] = -ox;
    x[4] = oy;
    y[4] = 0;
    x[5] = 0;
    y[5] = oy;
    x[6] = -oy;
    y[6] = 0;
    x[7] = 0;
    y[7] = -oy;
    for (int v = 0; v < sh; v += step) {
        int n = sh - v;
        if (n > step)
            n = step;
        int top = stride * v / sw;
        for (int i = 0; i < 8; i++) {
            int xofs = x[i], yofs = y[i];
            Vert *p = (Vert *)sceGuGetMemory(sizeof(Vert) * 2);
            p[0].u = 0;
            p[0].v = v;
            p[0].x = xofs;
            p[0].y = top + yofs;
            p[0].z = 0;
            p[1].u = sw * 480 / 512;
            p[1].v = v + n;
            p[1].x = stride * 480 / 512 + xofs;
            p[1].y = (v + n) * stride / sw + yofs;
            p[1].z = 0;
            sceGuDrawArray(6, 0x800102, 2, 0, p);
        }
    }
    sceGuScissor(0, 0, 480, 272);
}
