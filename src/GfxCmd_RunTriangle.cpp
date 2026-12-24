struct S1;
struct S1 { char pad0[0x14]; int texture; int blend; int vertices; };
extern "C" char D_80019F[];
extern "C" int Gfx_UseTexture(int);
extern "C" int Gfx_BindTexture(int, int, int);
extern "C" int func_0899699C(int);
extern "C" int sceGuTexFunc(int, int);
extern "C" int sceGuDrawArray(int, void*, int, int, int);
extern "C" int sceGuEnable(int);
extern "C" int GfxCmd_RunTriangle(S1* p0){ int r0 = Gfx_UseTexture(p0->texture); Gfx_BindTexture(r0, p0->blend, p0->texture); if (!(r0 != 0)) { func_0899699C(0x9); } if (!(p0->texture != 0x10000)) { sceGuTexFunc(0, 0); } sceGuDrawArray(0x4, (&D_80019F), 0x3, 0, p0->vertices); if (!(p0->texture != 0x10000)) { sceGuTexFunc(0, 0x1); } if (!(r0 != 0)) { sceGuEnable(0x9); } return 0x1; }
