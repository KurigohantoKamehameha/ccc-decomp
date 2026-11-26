X = 'extern "C" '
CH = 'struct Ch { int f0, f4, f8, fC, f10, f14, f18; int p1C[3]; unsigned char b28; char p29[7]; unsigned char b30, b31, b32; char p33; };\n' + X + 'Ch* D_08A29A98;\n'
SND = 'struct Snd { char pad[0x19C61]; unsigned char b61; char p62[6]; int f68; int f6C; unsigned char b70; char p71[3]; int f74; int f78; int f7C; };\n'
CL = 'static inline int Clamp(int v){ if (v < 0) return 0; if (v > 0x7F) return 0x7F; return v; }\n'
CANDS = {
 'func_08910808': ['struct O { char pad[0x34]; int f34; int f38; };\n' + X + 'void func_0890D8AC(int);\n' + X + 'void func_0897AC98(int);\n' + X + 'void func_08910808(O* o){ if (!o->f38) { func_0890D8AC(o->f34); func_0897AC98(o->f34); } }'],
 'func_089109A0': ['struct O { int a[5]; int f14; int p18[3]; unsigned char b24; char p[15]; int f34; };\n' + X + 'int func_0890D84C(int);\n' + X + 'int sceAtracAddStreamData(int, unsigned int);\n'
                   + X + 'void func_089109A0(O* o){ int n = func_0890D84C(o->f34); if (n < 0) return; if (sceAtracAddStreamData(o->f14, n) < 0) return; o->b24 = 0; }'],
 'func_089109E8': [X + 'int D_08ADFB88[];\n' + X + 'int func_089109E8(int i){ return D_08ADFB88[i]; }'],
 'func_08910A00': [X + 'unsigned char D_08ADFB84[];\n' + X + 'unsigned char func_08910A00(int i){ return D_08ADFB84[i]; }'],
 'func_08910A14': [X + 'int D_08A29A88[];\n' + X + 'void func_08910A14(int i){ if (D_08A29A88[i] > 0) D_08A29A88[i]--; }', X + 'int D_08A29A88[];\n' + X + 'void func_08910A14(int i){ int* p = &D_08A29A88[i]; if (*p > 0) (*p)--; }'],
 'func_08911058': [X + 'int func_0899AE50(int, int, int, int);\n' + X + 'int func_08911058(int a, int b, int c, int d){ return func_0899AE50(a, b, c, d); }'],
 'func_08911074': [X + 'int func_0899AF00(int, int, int, int);\n' + X + 'int func_08911074(int a, int b, int c, int d){ return func_0899AF00(a, b, c, d); }'],
 'func_08911308': [CH + X + 'int func_089115C0(int);\n' + X + 'void func_0899B8AC(int, int);\n' + X + 'void func_0899B9CC(int, int);\n' + X + 'void func_08911308(int id, int v){ int i = func_089115C0(id); if (i == -1) return; func_0899B8AC(D_08A29A98[i].f18, v); func_0899B9CC(D_08A29A98[i].f18, v); }'],
 'func_08911384': [X + 'int func_089115C0(int);\n' + X + 'int func_08911384(int id){ if (func_089115C0(id) == -1) return 0; return 1; }'],
 'func_08911478': [X + 'void func_0899B430(void);\n' + X + 'void func_08911574(void);\n' + X + 'void func_08911478(void){ func_0899B430(); func_08911574(); }'],
 'func_0891152C': [CH + X + 'unsigned char D_08A29A9C;\n' + X + 'int sceKernelWaitThreadEnd(int, void*);\n' + X + 'int sceKernelDeleteThread(int);\n' + X + 'int func_0891152C(void){ D_08A29A9C = 0; sceKernelWaitThreadEnd(D_08A29A98->f0, 0); sceKernelDeleteThread(D_08A29A98->f0); return 0; }'],
 'func_08911574': [CH + X + 'void func_08911574(void){ Ch* c = D_08A29A98; int i; for (i = 0; i < 32; i++, c++) { c->f4 = 0; c->b28 = 0; c->f8 = 0; c->fC = 0; c->f10 = 0; c->f14 = 0; c->f18 = 0; c->b30 = 0; c->b31 = 0; c->b32 = 0; } }',
                   CH + X + 'void func_08911574(void){ int i; for (i = 0; i < 32; i++) { Ch* c = &D_08A29A98[i]; c->f4 = 0; c->b28 = 0; c->f8 = 0; c->fC = 0; c->f10 = 0; c->f14 = 0; c->f18 = 0; c->b30 = 0; c->b31 = 0; c->b32 = 0; } }'],
 'func_089115C0': [CH + X + 'int func_089115C0(int id){ Ch* c = D_08A29A98; int i; for (i = 0; i < 32; i++, c++) { if (c->b28 && c->f14 == id) return i; } return -1; }'],
 'func_08911604': [X + 'int func_08911604(unsigned int m){ int i; for (i = 0; i < 32; i++) { if ((m >> i) & 1) return i; } return 0; }'],
 'func_08911F14': [SND + X + 'void func_08911F14(Snd* s, int a, int b, unsigned char c, int d, int e, int f){ s->f6C = a; s->f68 = b; s->b70 = c; s->f74 = d; s->f78 = e; s->f7C = f; }'],
 'func_08912388': [X + 'void func_08911090(int, int);\n' + X + 'void func_08912388(void* o, int ch, int v){ if (ch) func_08911090(ch, v); }'],
 'func_089123AC': [SND + CL + X + 'void func_08911190(int, int);\n' + X + 'void func_089123AC(Snd* s, int ch, int v){ if (ch) func_08911190(ch, Clamp((int)(v * (s->b61 / 10.0f)))); }',
                   SND + X + 'void func_08911190(int, int);\n' + X + 'void func_089123AC(Snd* s, int ch, int v){ int n; if (!ch) return; n = (int)(v * (s->b61 / 10.0f)); if (n < 0) n = 0; else if (n > 0x7F) n = 0x7F; func_08911190(ch, n); }'],
 'func_089124B0': [CL + X + 'void func_08911308(int, int);\n' + X + 'void func_089124B0(void* o, int ch, int v){ if (ch) func_08911308(ch, Clamp(v)); }'],
 'func_089124F8': ['struct O { char pad[0xA4]; int ids[0xF1]; };\n' + X + 'void func_089113C0(int);\n' + X + 'void func_089124F8(O* o, int i){ if (i < 0 || i > 0xF0) return; if (o->ids[i] == -1) return; func_089113C0(o->ids[i]); }',
                   'struct O { char pad[0xA4]; int ids[0xF1]; };\n' + X + 'void func_089113C0(int);\n' + X + 'void func_089124F8(O* o, int i){ if (i >= 0 && i <= 0xF0 && o->ids[i] != -1) func_089113C0(o->ids[i]); }'],
 'func_08912538': [SND + X + 'void func_08911478(void);\n' + X + 'void func_08912538(Snd* s){ func_08911478(); s->f68 = -1; s->f6C = -1; s->b70 = 0; s->f74 = 0; s->f78 = 0x7F; s->f7C = 0x40; }'],
 'func_08912B18': ['struct O { char pad[0x468]; int a[1]; };\n' + X + 'int func_08912CCC(O*, int, int);\n' + X + 'void func_08912B70(O*, int, int);\n' + X + 'void func_08912B18(O* o, int i, int x){ if (func_08912CCC(o, i, x)) func_08912B70(o, o->a[i], x); }'],
}
