X = 'extern "C" '
N = 'struct N { N* prev; N* next; };\n'
HP = 'struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };\n' + X + 'char D_08A2D050[];\n'
PD = 'struct Btn { int fC; unsigned int f10; };\nstruct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };\n'
PD2 = 'struct Pad { unsigned char b0; char p[3]; int f4; int f8; struct { int fC; unsigned int f10; } e[16]; };\n'
def dd(f): return [X + 'void func_088E1B34(void*);\n' + X + 'void %s(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }' % f]
CANDS = {
 'func_0890E5AC': [N + X + 'N* func_0890E5AC(N* n){ n->prev = 0; n->next = 0; return n; }'],
 'func_0890E5BC': dd('func_0890E5BC'), 'func_0890E870': dd('func_0890E870'),
 'func_0890E5E8': [N + X + 'void func_0890E5E8(N* n){ if (n->prev) n->prev->next = n->next; if (n->next) n->next->prev = n->prev; n->next = 0; n->prev = 0; }'],
 'func_0890E618': [N + X + 'void func_0890E618(N* n, N* m){ if (n->next) { n->next->prev = m; m->next = n->next; } n->next = m; m->prev = n; }'],
 'func_0890E63C': [HP + X + 'Hp* func_0890E63C(Hp* h){ h->vt = D_08A2D050; h->f0 = 0; h->f4 = 0; h->f8 = 0; h->bC = 0; h->bD = 0; h->f14 = 3; h->f10 = 0x10; return h; }'],
 'func_0890E674': [HP + X + 'void func_088E1B34(void*);\n' + X + 'void func_0890E674(Hp* h, int flag){ if (h) { h->vt = D_08A2D050; h->f0 = 0; h->f4 = 0; if (flag & 1) func_088E1B34(h); } }'],
 'func_0890E6B0': [HP + X + 'char D_089BE770[];\n' + X + 'void* func_088E1918(int);\n' + X + 'void* func_0890E784(void*, unsigned int, int, int, const char*, int);\n' + X + 'void* func_0890E6B0(Hp* h, unsigned int size){ return func_0890E784(func_088E1918(h->f14), size, 3, h->f10, D_089BE770, 0x120); }'],
 'func_0890E704': [HP + X + 'void* func_088E1918(int);\n' + X + 'void func_0890E7CC(void*, void*);\n' + X + 'void func_0890E704(Hp* h, void* p){ func_0890E7CC(func_088E1918(h->f14), p); }'],
 'func_0890E738': [X + 'int func_0890BD18(int, int, int);\n' + X + 'int func_0890E738(int a, int b, int c){ return func_0890BD18(a, c, 0); }'],
 'func_0890E758': [X + 'int func_0890C304(int, int, int, int);\n' + X + 'int func_0890E758(int a, int b, int c, int d){ return func_0890C304(b, a, d, 1); }'],
 'func_0890E784': [X + 'void* func_0890BE04(void*, unsigned int, int, const char*, int);\n' + X + 'void* func_0890E784(void* h, unsigned int size, int x, int align, const char* file, int line){ return func_0890BE04(h, size, align, file, line); }'],
 'func_0890E7A8': [X + 'void* func_0890BFF0(void*, unsigned int, int, const char*, int);\n' + X + 'void* func_0890E7A8(void* h, unsigned int size, int x, int align, const char* file, int line){ return func_0890BFF0(h, size, align, file, line); }'],
 'func_0890E7CC': [X + 'void func_0890C1E0(void*, void*);\n' + X + 'void func_0890E7CC(void* h, void* p){ func_0890C1E0(h, p); }'],
 'func_0890E7E8': [X + 'int func_0890C2FC(void*);\n' + X + 'int func_0890E7E8(void* h){ return func_0890C2FC(h); }'],
 'func_0890E804': [X + 'void func_0890E804(void){ }'],
 'func_0890E80C': [PD + X + 'int sceCtrlSetSamplingMode(int);\n' + X + 'int sceCtrlSetSamplingCycle(int);\n' + X + 'void func_0890E89C(Pad*);\n' + X + 'void func_0890E8CC(Pad*, unsigned char, unsigned char);\n'
                   + X + 'Pad* func_0890E80C(Pad* p){ sceCtrlSetSamplingMode(1); sceCtrlSetSamplingCycle(0); p->b0 = 1; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, 1, 0); return p; }'],
 'func_0890E89C': [PD + X + 'void func_0890E89C(Pad* p){ int i; for (i = 0; i < 16; i++) { p->e[i].fC = 3; p->e[i].f10 = 0; } p->f8 = 0xFFFF; }'],
 'func_0890E8CC': [PD + X + 'void func_0890E89C(Pad*);\n' + X + 'void func_0890E8CC(Pad* p, unsigned char a, unsigned char b){ if (p->b0 != a) { p->b0 = a; if (!b) { if (a) p->f8 = 0xFFFF; else func_0890E89C(p); } } }'],
 'func_0890E91C': [PD + X + v for v in [
   'unsigned char func_0890E91C(Pad* p, int i, unsigned int mod, unsigned int th){ unsigned int v = p->e[i].f10; unsigned int d; unsigned char r; if (v == 1) return 1; if (v < th) return 0; d = v - th; r = 0; if (d == 0 || d % mod == 0) r = 1; return r; }',
   'bool func_0890E91C(Pad* p, int i, unsigned int mod, unsigned int th){ unsigned int v = p->e[i].f10; unsigned int d; if (v == 1) return true; if (v < th) return false; d = v - th; return d == 0 || d % mod == 0; }',
   'bool func_0890E91C(Pad* p, int i, int mod, unsigned int th){ unsigned int v = p->e[i].f10; int d; if (v == 1) return true; if (v < th) return false; d = v - th; return d == 0 || d % mod == 0; }',
   'unsigned char func_0890E91C(Pad* p, int i, int mod, unsigned int th){ unsigned int v = p->e[i].f10; int d; unsigned char r; if (v == 1) return 1; if (v < th) return 0; d = v - th; r = 0; if (d == 0 || d % mod == 0) r = 1; return r; }']],
 'func_0890E978': [PD + X + 'unsigned char func_0890E91C(Pad*, int, int, unsigned int);\n' + X + 'unsigned char func_0890E978(Pad* p, int i){ if (p->e[i].f10 < 0x20) return func_0890E91C(p, i, 2, 0x10); return func_0890E91C(p, i, 1, 0); }'],
 'func_0890E9E8': [PD + X + 'unsigned char func_0890E91C(Pad*, int, int, unsigned int);\n' + X + 'unsigned char func_0890E9E8(Pad* p, int i){ return func_0890E91C(p, i, 4, 8); }'],
}
