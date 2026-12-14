typedef struct V4 { float x, y, z, w; } V4;
typedef struct Vt { float u, v; unsigned int c; float x, y, z; } Vt;
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
void func_088F8F34(V4 *p, int a, unsigned int color)
{
    Vt *v = sceGuGetMemory(sizeof(Vt) * 3);
    int i;
    for (i = 0; i < 3; i++) {
        v[i].x = p[i].x;
        v[i].y = p[i].y;
        v[i].z = p[i].z;
        v[i].c = color;
    }
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].u = 1.0f;
    v[1].v = 0.0f;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    sceGuDrawArray(4, 0x19F, 3, 0, v);
}
