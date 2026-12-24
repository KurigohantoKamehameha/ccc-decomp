extern "C" {
struct Vtx {
    short u, v, x, y, z;
};

extern int g_GuPixelFormat;
char *sceGeEdramGetAddr(void);
void sceGuTexImage(int, int, int, int, void *);
void sceGuDrawBufferList(int, void *, int);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, void *, void *);

inline int Min(int a, int b)
{
    return a > b ? b : a;
}

void ScreenFx_DrawToBuffer(void *buf, int bw, int off, int size, int x, int y)
{
    int i, n;
    sceGuTexImage(0, size, size, size, sceGeEdramGetAddr() + off);
    sceGuDrawBufferList(g_GuPixelFormat, buf, bw);
    int step = 128;
    n = size * 480 / 512;
    for (i = 0; i < n; i += step) {
        int h = Min(n - i, step);
        Vtx *v = (Vtx *)sceGuGetMemory(20);
        int at = h + i;
        v[0].u = i;
        v[0].v = 0;
        v[0].x = bw * i / size + x;
        v[0].y = y;
        v[0].z = 0;
        v[1].u = at;
        v[1].v = size * 272 / 512;
        v[1].x = at * bw / size + x;
        v[1].y = bw * 272 / 512 + y;
        v[1].z = 0;
        sceGuDrawArray(6, 0x800102, 2, 0, v);
    }
}
}
