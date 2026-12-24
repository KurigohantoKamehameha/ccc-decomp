struct Rect;
extern "C" {
struct Vtx {
    short u, v, x, y, z;
};

struct Rc {
    int x0, y0, x1, y1;
};

extern int g_GuPixelFormat;
char *sceGeEdramGetAddr(void);
void sceGuTexImage(int, int, int, int, void *);
void sceGuDrawBufferList(int, int, int);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, void *, void *);

inline int Min(int a, int b)
{
    return a > b ? b : a;
}

inline int Conv(int a, int b)
{
    return a * b / 512;
}

void ScreenFx_DrawRect(int buf, int bw, int off, int size, Rect *dst, Rect *src)
{
    sceGuTexImage(0, size, size, size, sceGeEdramGetAddr() + off);
    sceGuDrawBufferList(g_GuPixelFormat, buf, bw);
    int step = 128;
    int sw = Conv(((Rc *)src)->x1 - ((Rc *)src)->x0, size);
    int dw = Conv(((Rc *)dst)->x1 - ((Rc *)dst)->x0, bw);
    int i = Conv(((Rc *)src)->x0, size);
    int h = Conv(((Rc *)src)->x1, size);
    for (; i < h; i += step, h = Conv(((Rc *)src)->x1, size)) {
        h = Min(h - i, step);
        Vtx *v = (Vtx *)sceGuGetMemory(20);
        v[0].u = i;
        v[0].v = Conv(((Rc *)src)->y0, size);
        v[0].x = (i - Conv(((Rc *)src)->x0, size)) * dw / sw + Conv(((Rc *)dst)->x0, bw);
        v[0].y = Conv(((Rc *)dst)->y0, size);
        v[0].z = 0;
        int e = h + i;
        v[1].u = e;
        v[1].v = Conv(((Rc *)src)->y1, size);
        int x = (e - Conv(((Rc *)src)->x0, size)) * dw / sw;
        v[1].x = x + Conv(((Rc *)dst)->x0, bw);
        v[1].y = Conv(((Rc *)dst)->y1, bw);
        v[1].z = 0;
        sceGuDrawArray(6, 0x800102, 2, 0, v);
    }
}
}
