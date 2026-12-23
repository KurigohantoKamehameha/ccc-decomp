struct Vtx { unsigned int color; float x, y, z; };
struct O { char p[8]; int f8, fC, f10, f14, f18; unsigned int f1C; };
struct Vtx *sceGuGetMemory(int); void func_0899699C(int); void Gfx_BindTexture(int, int, int); void sceGuDrawArray(int, int, int, void *, void *); void sceGuEnable(int);
int GfxCmd_RunRectOutline(struct O *o){ struct Vtx *v = sceGuGetMemory(0x50); unsigned int c; func_0899699C(9); Gfx_BindTexture(0, o->f18, -1); v[0].x = o->f8; v[0].y = o->fC; v[1].x = o->f10; v[1].y = o->fC; v[2].x = o->f10; v[2].y = o->f14; v[3].x = o->f8; v[3].y = o->f14; v[4].x = o->f8; v[4].y = o->fC; c = o->f1C; v[0].color = c; v[1].color = c; v[2].color = c; v[3].color = c; v[4].color = c; sceGuDrawArray(2, 0x80019C, 5, 0, v); sceGuEnable(9); return 1; }
