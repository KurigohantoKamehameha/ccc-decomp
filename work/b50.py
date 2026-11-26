X = 'extern "C" '
SO = 'struct SO { char pad[0xA4]; int ids[0xF1]; };\n'
M = 'struct M { unsigned char b0, b1; char p[2]; };\nstruct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };\n'
def fwd(f, g): return [M + X + 'void %s(M*);\n' % g + X + 'void %s(W* w){ %s(&w->m48); }' % (f, g)]
def dtor(f, vt, g): return [M + X + 'char %s[];\n' % vt + X + 'void %s(M*, int);\n' % g + X + 'void func_0890F004(W*, int);\n' + X + 'void func_088E1B34(void*);\n'
                            + X + 'void %s(W* w, int flag){ if (w) { w->vt = %s; %s(&w->m48, 2); func_0890F004(w, 0); if (flag & 1) func_088E1B34(w); } }' % (f, vt, g)]
CANDS = {
 'func_08912CCC': ['struct O { char pad[0x468]; int a[0x32F6]; };\n' + X + 'int func_08910440(int);\n' + X + 'int func_08912CCC(O* o, int i){ int id; if (i < 0 || i >= 0x32F6) return 0; id = o->a[i]; if (id == -1) return 0; if (func_08910440(id)) return 1; return 0; }'],
 'func_08912D28': [X + 'int func_08910440(int);\n' + X + 'int func_08912D28(void* o, int x){ if (func_08910440(x)) return 1; return 0; }'],
 'func_08912D60': [X + 'unsigned char D_08ADFB90[];\n' + X + 'int func_08912D60(void* o, int i){ if (D_08ADFB90[i]) return 1; return 0; }'],
 'func_08912F08': [X + 'void func_08912538(void*);\n' + X + 'void func_08912E54(void*, int);\n' + X + 'void func_08912F08(void* o){ func_08912538(o); func_08912E54(o, 0); }'],
 'func_08912F38': [SO + X + 'void func_08912F08(SO*);\n' + X + 'void func_08911DD8(SO*, int);\n' + X + 'int func_08912F38(SO* o){ int i; func_08912F08(o); for (i = 0; i < 0xF1; i++) { if (o->ids[i] != -1) func_08911DD8(o, i); } return 1; }',
                   SO + X + 'void func_08912F08(SO*);\n' + X + 'void func_08911DD8(SO*, int);\n' + X + 'int func_08912F38(SO* o){ int r = 1; int i; func_08912F08(o); for (i = 0; i < 0xF1; i++) { if (o->ids[i] != -1) func_08911DD8(o, i); } return r; }'],
 'func_08912FB4': ['struct St { char d[0x40]; };\nstruct O { int a; St s[2]; };\n' + X + 'void func_08910808(St*);\n' + X + 'void func_08912FB4(O* o){ int i; for (i = 0; i < 2; i++) func_08910808(&o->s[i]); }'],
 'func_08913248': [X + 'int func_0890FEF8(int, int, int, int);\n' + X + 'int func_08913248(int a, int b, int c, int d){ return func_0890FEF8(a, b, c, d); }'],
 'func_08913264': [X + 'void* func_0890C820(void*, int, int, int, int, int);\n' + X + 'void* func_08913264(void* x, void* src){ return func_0890C820(src, 0, 0, -1, 0, 0); }'],
 'func_08913E1C': ['struct T { char pad[0x34]; unsigned char b34; };\n' + X + 'T* D_08A29AA8;\n' + X + 'void func_08913E1C(void){ if (D_08A29AA8) D_08A29AA8->b34 = 1; D_08A29AA8 = 0; }'],
 'func_08913E38': [X + 'void* D_08A29AA8;\n' + X + 'void* func_08913E38(void){ return D_08A29AA8; }'],
 'func_08913E44': fwd('func_08913E44', 'func_08914AE4'), 'func_08913E60': fwd('func_08913E60', 'func_08914A6C'), 'func_08913E7C': fwd('func_08913E7C', 'func_08914BE4'),
 'func_08913E98': fwd('func_08913E98', 'func_08914B7C'), 'func_08913EB4': fwd('func_08913EB4', 'func_08914BDC'),
 'func_08913FE8': dtor('func_08913FE8', 'D_08A2D0A8', 'func_08914A10'), 'func_08914094': dtor('func_08914094', 'D_08A2D0D8', 'func_08914DBC'),
 'func_08914050': [M + X + 'char D_08A2D0D8[];\n' + X + 'void func_0890EF1C(W*, int);\n' + X + 'void func_08914DA0(M*);\n' + X + 'W* func_08914050(W* w){ func_0890EF1C(w, 0); w->vt = D_08A2D0D8; func_08914DA0(&w->m48); w->b314 = 0; return w; }'],
 'func_089140FC': [M + X + 'void func_08914DF0(M*);\n' + X + 'void func_089142A8(W*);\n' + X + 'void func_089140FC(W* w){ if (w->b314) { func_08914DF0(&w->m48); if (!w->m48.b0) func_089142A8(w); } }'],
 'func_08914140': [X + 'void func_08914140(void){ }'],
 'func_089141D0': [M + X + 'void func_08914F28(M*);\n' + X + 'void func_089141D0(W* w){ if (w->b314) { unsigned char r = 0; if (w->m48.b0 && w->m48.b1) r = 1; if (r) func_08914F28(&w->m48); } }',
                   M + 'static inline unsigned char Ready(M* m){ return m->b0 && m->b1; }\n' + X + 'void func_08914F28(M*);\n' + X + 'void func_089141D0(W* w){ if (w->b314 && Ready(&w->m48)) func_08914F28(&w->m48); }'],
 'func_089142A8': [M + X + 'char D_08B64380[];\n' + X + 'void func_0890E8CC(void*, unsigned char, unsigned char);\n' + X + 'void func_089142A8(W* w){ w->b314 = 0; func_0890E8CC(D_08B64380, 1, 0); }'],
}
