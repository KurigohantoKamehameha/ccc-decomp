struct Vtx { unsigned int color; float x, y, z; };
struct O { char p[8]; float f8, fC, f10, f14; int f18; unsigned int f1C; unsigned int f20; };
struct Vtx *sceGuGetMemory(int); void func_0899699C(int); void Gfx_BindTexture(int, int, int); void sceGuDrawArray(int, int, int, void *, void *); void sceGuEnable(int);
int GfxCmd_RunLine(struct O *o)
{
    struct Vtx *v = sceGuGetMemory(0x20);
    int r;
    func_0899699C(9);
    Gfx_BindTexture(0, o->f18, -1);
    v[0].x = o->f8;
    v[0].y = o->fC;
    v[0].color = o->f1C;
    v[1].x = o->f10;
    v[1].y = o->f14;
    v[1].color = o->f20;
    r = 1;
    sceGuDrawArray(1, 0x80019C, 2, 0, v);
    sceGuEnable(9);
    return r;
}
