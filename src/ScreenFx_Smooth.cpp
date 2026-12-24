extern "C" {
typedef struct Vtx {
    short u, v;
    short x, y, z;
} Vtx;

extern int g_GuPixelFormat;
char *sceGeEdramGetAddr(void);
void sceGuTexImage(int, int, int, int, void *);
void sceGuDrawBufferList(int, int, int);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
}

extern "C" void ScreenFx_Smooth(int addr, int size, int count)
{
    int i, j, rows, h;
    short step;
    void *p = sceGeEdramGetAddr() + addr;
    sceGuTexImage(0, size, size, size, p);
    unsigned char b = 8;
    sceGuDrawBufferList(g_GuPixelFormat, addr, size);
    step = b;
    rows = 272 * size / 512;
    for (i = 0; i < rows; i += step) {
        Vtx *v;
        h = rows - i;
        if (step < h)
            h = step;
        v = (Vtx *)sceGuGetMemory(sizeof(Vtx) * 2);
        v[0].u = 0;
        v[0].v = i;
        v[0].x = 0;
        v[0].y = i;
        v[0].z = 0;
        v[1].u = 480 * size / 512;
        v[1].v = h + i;
        v[1].x = 480 * size / 512;
        v[1].y = h + i;
        v[1].z = 0;
        for (j = 0; j < count; j++)
            sceGuDrawArray(6, 0x800102, 2, 0, v);
    }
}
