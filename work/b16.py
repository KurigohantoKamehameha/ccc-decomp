X = 'extern "C" '
CAMH = 'struct Camera { unsigned int dirty; int f4, f8; int fC; int f10; float fov; float f18; float f1C; Vec4 eye; Vec4 at; Vec4 up; };\n'
VECS = ['struct Vec4 { float x, y, z, w; };\n', 'struct Vec4 { float x, y, z; int w; };\n',
        'struct Vec4 { float x, y, z, w; void Set(const Vec4& v){ x = v.x; y = v.y; z = v.z; w = v.w; } };\n',
        'struct Vec4 { float x, y, z, w; Vec4& operator=(const Vec4& v){ x = v.x; y = v.y; z = v.z; w = v.w; return *this; } };\n']
def cam(f, m):
    out = []
    for V in VECS:
        H = V + CAMH
        out += [H + X + 'void %s(Camera* c, const Vec4* v){ c->%s = *v; c->dirty |= 2; }' % (f, m),
                H + X + 'void %s(Camera* c, const Vec4* v){ Vec4* d = &c->%s; *d = *v; c->dirty |= 2; }' % (f, m),
                H + X + 'void %s(Camera* c, const Vec4& v){ c->%s = v; c->dirty |= 2; }' % (f, m)]
        if 'Set' in V:
            out.append(H + X + 'void %s(Camera* c, const Vec4* v){ c->%s.Set(*v); c->dirty |= 2; }' % (f, m))
    out.append(VECS[0] + CAMH + X + 'void %s(Camera* c, const Vec4* v){ Vec4* d = &c->%s; d->x = v->x; d->y = v->y; d->z = v->z; d->w = v->w; c->dirty |= 2; }' % (f, m))
    out.append('typedef float Vec4[4];\n' + CAMH + X + 'void %s(Camera* c, const float* v){ float* d = c->%s; d[0] = v[0]; d[1] = v[1]; d[2] = v[2]; d[3] = v[3]; c->dirty |= 2; }' % (f, m))
    return out
O12 = 'struct O { char pad[0x48]; int f48; };\n'
G2 = X + 'int D_08A2974C;\n' + X + 'int D_08A29750;\n'
A = (X + 'const char D_089BE000[];\n' + X + 'void* func_088E1918(int);\n' + X + 'void* func_0890E784(void*, unsigned int, int, int, const char*, int);\n'
     + X + 'void* func_0890E7A8(void*, unsigned int, int, int, const char*, int);\n')
CANDS = {
 'func_088F2C24': cam('func_088F2C24', 'eye'),
 'func_088F2C64': cam('func_088F2C64', 'at'),
 'func_088F2CA4': cam('func_088F2CA4', 'up'),
 'func_088E12E4': [O12 + X + 'int func_088E12E4(O* o){ switch (o->f48) { case 1: case 2: case 3: return 1; } return 0; }',
                   O12 + X + 'int func_088E12E4(O* o){ switch (o->f48) { case 0: return 0; case 1: case 2: case 3: return 1; default: return 0; } }',
                   O12 + X + 'int func_088E12E4(O* o){ int s = o->f48; if (s > 0) { if (s < 4) return 1; return 0; } if (s < 0) return 0; return 0; }',
                   O12 + X + 'int func_088E12E4(O* o){ int r = 0; switch (o->f48) { case 0: break; case 1: case 2: case 3: r = 1; break; } return r; }',
                   O12 + X + 'int func_088E12E4(O* o){ int r = 0; switch (o->f48) { case 1: case 2: case 3: r = 1; break; default: break; } return r; }',
                   O12 + X + 'int func_088E12E4(O* o){ switch (o->f48) { case 0: break; case 1: return 1; case 2: return 1; case 3: return 1; } return 0; }',
                   O12 + X + 'bool func_088E12E4(O* o){ switch (o->f48) { case 1: case 2: case 3: return true; default: return false; } }'],
 'func_088E2C74': [G2 + X + 'void func_088E2C74(void){ int n = D_08A2974C; int d = 0; if (n - 2) D_08A29750 = D_08A29750 + n - 2; D_08A2974C = 0; }',
                   G2 + X + 'void func_088E2C74(void){ int d = 0; int n = D_08A2974C; if (n != 2) { d = n - 2; D_08A29750 += d; } D_08A2974C = 0; }',
                   G2 + X + 'void func_088E2C74(void){ int d = 0; int n = D_08A2974C; d = n - 2; if (d) D_08A29750 = n + D_08A29750 - 2; D_08A2974C = 0; }',
                   G2 + X + 'int func_088E2C74(void){ int n = D_08A2974C; int d = 0; if (n != 2) D_08A29750 = n + D_08A29750 - 2; D_08A2974C = 0; return d; }',
                   G2 + X + 'void func_088E2C74(int x){ int n = D_08A2974C; if (n != 2) D_08A29750 = n + D_08A29750 - 2; D_08A2974C = 0; }',
                   G2 + X + 'void func_088E2C74(int x, int y){ int n = D_08A2974C; if (n != 2) D_08A29750 = n + D_08A29750 - 2; D_08A2974C = 0; }',
                   G2 + X + 'void func_088E2C74(void){ int lag = 0; if (D_08A2974C != 2) { lag = D_08A2974C - 2; D_08A29750 += D_08A2974C - 2; } D_08A2974C = 0; }',
                   G2 + X + 'void func_088E2C74(void){ int n = D_08A2974C; int skip = 0; if (n - 2 != 0) { skip = n - 2; D_08A29750 = D_08A29750 + skip; } D_08A2974C = 0; }',
                   G2 + X + 'void func_088E2C74(void){ int n = D_08A2974C; int i; for (i = 0; n - 2 != 0 && i == 0; i++) D_08A29750 = n + D_08A29750 - 2; D_08A2974C = 0; }'],
 'func_088E1A24': [A + X + 'void* func_088E1A24(unsigned int size, int high){ if (high) return func_0890E7A8(func_088E1918(3), size, 2, 0x10, D_089BE000, 0x9E); return func_0890E784(func_088E1918(3), size, 2, 0x10, D_089BE000, 0x9D); }',
                   A + X + 'void* func_088E1A24(unsigned int size, bool high){ if (high) return func_0890E7A8(func_088E1918(3), size, 2, 0x10, D_089BE000, 0x9E); else return func_0890E784(func_088E1918(3), size, 2, 0x10, D_089BE000, 0x9D); }',
                   A + X + 'void* func_088E1A24(unsigned int size, int high){ const char* f = D_089BE000; void* p; if (high) p = func_0890E7A8(func_088E1918(3), size, 2, 0x10, f, 0x9E); else p = func_0890E784(func_088E1918(3), size, 2, 0x10, f, 0x9D); return p; }',
                   A + X + 'void* func_088E1A24(unsigned int size, int high){ volatile unsigned int s = size; const char* volatile f = D_089BE000; if (high) return func_0890E7A8(func_088E1918(3), s, 2, 0x10, f, 0x9E); return func_0890E784(func_088E1918(3), s, 2, 0x10, f, 0x9D); }',
                   A + X + 'void* func_088E1A24(unsigned int size, int high){ struct { unsigned int s; const char* f; } t; t.s = size; t.f = D_089BE000; if (high) return func_0890E7A8(func_088E1918(3), t.s, 2, 0x10, t.f, 0x9E); return func_0890E784(func_088E1918(3), t.s, 2, 0x10, t.f, 0x9D); }'],
}
H3 = ('struct H { unsigned short h0, h2; int pad[2]; void* fC; };\nstruct Src { int pad[3]; H* fC; };\nstruct Obj { int w[256]; int f400; int f404; void* f408; Src* f40C; };\n'
      + X + 'void* memcpy(void*, const void*, unsigned int);\n')
b3c = ['void func_088E3C04(Obj* o, Src* s){ o->f40C = s; o->f408 = s->fC->fC; if (s->fC) { H* h = s->fC; if (h->h0 >= 3 && h->h0 < 4) memcpy(o->w, h->fC, h->h2 * 4); } }',
       'void func_088E3C04(Obj* o, Src* s){ o->f40C = s; o->f408 = s->fC->fC; if (s->fC) { H* h = s->fC; int t = h->h0; int n = h->h2; if (t >= 3 && t < 4) memcpy(o->w, h->fC, n * 4); } }',
       'void func_088E3C04(Obj* o, Src* s){ o->f40C = s; o->f408 = s->fC->fC; if (s->fC) { H* h = s->fC; unsigned short n = h->h2; if (h->h0 >= 3 && h->h0 < 4) memcpy(o, h->fC, n << 2); } }',
       'void func_088E3C04(Obj* o, Src* s){ H* h; o->f40C = s; o->f408 = s->fC->fC; if ((h = s->fC) != 0) { if (h->h0 >= 3 && h->h0 < 4) memcpy(o, h->fC, h->h2 * 4); } }',
       'void func_088E3C04(Obj* o, Src* s){ o->f40C = s; o->f408 = s->fC->fC; H* h = s->fC; if (h) { if (h->h0 >= 3) { if (h->h0 < 4) memcpy(o, h->fC, h->h2 * 4); } } }',
       'void func_088E3C04(Obj* o, Src* s){ o->f40C = s; o->f408 = s->fC->fC; if (s->fC) { H* h = s->fC; switch (h->h0) { case 3: memcpy(o, h->fC, h->h2 * 4); break; } } }']
CANDS['func_088E3C04'] = [H3 + X + v for v in b3c]
P = ('struct Node { void* data; Node* prev; Node* next; };\nstruct List { int a, b, c; };\nstruct Pool { int n; int sz; List list; };\n'
     + X + 'void* func_088E19DC(unsigned int);\n' + X + 'void func_088E418C(List*);\n' + X + 'void func_088E41B8(List*, Node*);\n')
b48 = ['Pool* func_088E4048(int sz, int n){ Pool* p = (Pool*)func_088E19DC((sz + 0xC) * n + 0x14); Node* nd; int i; func_088E418C(&p->list); p->n = n; p->sz = sz; for (i = 0, nd = (Node*)(p + 1); i < n; i++) { nd->data = nd + 1; func_088E41B8(&p->list, nd); nd = (Node*)((char*)nd + sz + sizeof(Node)); } return p; }',
       'Pool* func_088E4048(int sz, int n){ int i; char* q; Pool* p = (Pool*)func_088E19DC((sz + 0xC) * n + 0x14); func_088E418C(&p->list); p->n = n; p->sz = sz; q = (char*)(p + 1); for (i = 0; i < n; i++) { ((Node*)q)->data = q + sizeof(Node); func_088E41B8(&p->list, (Node*)q); q += sz + sizeof(Node); } return p; }',
       'Pool* func_088E4048(int sz, int n){ Pool* p = (Pool*)func_088E19DC((sz + 0xC) * n + 0x14); func_088E418C(&p->list); p->n = n; p->sz = sz; { Node* nd = (Node*)(p + 1); int i; for (i = 0; i < n; i++) { nd->data = nd + 1; func_088E41B8(&p->list, nd); nd = (Node*)((char*)nd + sz + sizeof(Node)); } } return p; }',
       'Pool* func_088E4048(int sz, int n){ Pool* p; Node* nd; int i; p = (Pool*)func_088E19DC((sz + 0xC) * n + 0x14); func_088E418C(&p->list); p->n = n; p->sz = sz; nd = (Node*)&p[1]; for (i = 0; i < n; i++) { nd->data = &nd[1]; func_088E41B8(&p->list, nd); nd = (Node*)((char*)nd + sz + 0xC); } return p; }',
       'Pool* func_088E4048(int sz, int n){ int i; Pool* p = (Pool*)func_088E19DC((sz + 0xC) * n + 0x14); List* l = &p->list; Node* nd = (Node*)(p + 1); func_088E418C(l); p->n = n; p->sz = sz; for (i = 0; i < n; i++) { nd->data = nd + 1; func_088E41B8(l, nd); nd = (Node*)((char*)nd + sz + sizeof(Node)); } return p; }']
CANDS['func_088E4048'] = [P + X + v for v in b48]
Q = 'struct Node { void* data; };\nstruct P { int n; int sz; int s8; Node* first; };\n' + X + 'void func_088E41D0(Node*);\n'
b18 = ['void* func_088E4118(P* p){ Node* end; Node* n; void* d; if (!p) return 0; end = (Node*)&p->s8; n = p->first; if (n == end) return 0; d = n->data; func_088E41D0(n); return d; }',
       'void* func_088E4118(P* p){ if (p) { P* q = p; Node* n = q->first; if (n != (Node*)&q->s8) { void* d = n->data; func_088E41D0(n); return d; } } return 0; }',
       'void* func_088E4118(P* p){ void* d; Node* n; if (!p) return 0; n = p->first; if (n == (Node*)&p->s8) return 0; d = n->data; func_088E41D0(n); return d; }',
       'void* func_088E4118(P* p){ if (p != 0 && p->first != (Node*)&p->s8) { Node* n = p->first; void* d = n->data; func_088E41D0(n); return d; } return 0; }',
       'void* func_088E4118(P* p){ if (p) { char* q = (char*)p; Node* n = *(Node**)(q + 0xC); if (n != (Node*)(q + 8)) { void* d = n->data; func_088E41D0(n); return d; } } return 0; }']
CANDS['func_088E4118'] = [Q + X + v for v in b18]
T = ('struct Ent { void* p0; int id; int f8; void* fC; };\n' + X + 'Ent D_08B68AD8[256];\n' + X + 'void func_088E1B68(void*);\n')
b56 = [('void func_0890C958(void*);\n', 'void func_088E56F0(int i){ Ent* e = &D_08B68AD8[i]; if (e->fC) { void* p; func_088E1B68(e->fC); p = e->p0; if (p) func_0890C958(e->p0); e->fC = 0; e->id = -1; e->f8 = 0; } }'),
       ('void func_0890C958(void*);\n', 'void func_088E56F0(int i){ Ent* e = &D_08B68AD8[i]; if (e->fC) { func_088E1B68(e->fC); if (e->p0) { func_0890C958(e->p0); } e->fC = 0; e->id = -1; e->f8 = 0; } }'),
       ('struct Res { int a; };\nvoid func_0890C958(Res*);\n', 'void func_088E56F0(int i){ Ent* e = &D_08B68AD8[i]; if (e->fC) { func_088E1B68(e->fC); if (e->p0) func_0890C958((Res*)e->p0); e->fC = 0; e->id = -1; e->f8 = 0; } }'),
       ('void func_0890C958(void*);\nstatic inline void Free(void* p){ if (p) func_0890C958(p); }\n', 'void func_088E56F0(int i){ Ent* e = &D_08B68AD8[i]; if (e->fC) { func_088E1B68(e->fC); Free(e->p0); e->fC = 0; e->id = -1; e->f8 = 0; } }'),
       ('void func_0890C958(void*);\n', 'void func_088E56F0(int i){ Ent* e = &D_08B68AD8[i]; if (e->fC) { func_088E1B68(e->fC); if (e->p0 != 0) func_0890C958(e->p0); e->fC = 0; e->id = -1; e->f8 = 0; } return; }'),
       ('void func_0890C958(void*);\n', 'void func_088E56F0(int i){ if (D_08B68AD8[i].fC) { Ent* e = &D_08B68AD8[i]; func_088E1B68(e->fC); if (e->p0) func_0890C958(e->p0); e->fC = 0; e->id = -1; e->f8 = 0; } }')]
CANDS['func_088E56F0'] = [T + X + a + X + b for a, b in b56]
S = ('struct S34 { int x; char pad[0x30]; };\nstruct S28 { int x; char pad[0x24]; };\nstruct P2 { int a; char* b; };\nstruct H { short flags; short pad; int n4; int f8; P2* fC; };\nstruct O { char pad[0x30]; int f30; };\n')
b5a = ['int func_088E5A30(O* o, H* h, int k){ short fl = h->flags; P2* p = &h->fC[k]; char* b = p->b; int a = p->a; int base = o->f30; if (fl & 2) return ((S34*)b)[a - 1].x + base; return ((S28*)b)[a - 1].x + base; }',
       'int func_088E5A30(O* o, H* h, int k){ int fl = h->flags & 2; P2* p = &h->fC[k]; char* b = p->b; int a = p->a; if (fl) return ((S34*)b)[a - 1].x + o->f30; return ((S28*)b)[a - 1].x + o->f30; }',
       'int func_088E5A30(O* o, H* h, int k){ short fl = h->flags; P2* t = h->fC; P2* p = &t[k]; char* b = p->b; int a = p->a; if (fl & 2) return ((S34*)b)[a - 1].x + o->f30; return ((S28*)b)[a - 1].x + o->f30; }',
       'int func_088E5A30(O* o, H* h, int k){ short fl = h->flags; char* b = h->fC[k].b; int a = h->fC[k].a; int base = o->f30; if (fl & 2) return ((S34*)b)[a - 1].x + base; else return ((S28*)b)[a - 1].x + base; }',
       'int func_088E5A30(O* o, H* h, int k){ short fl = h->flags; P2 p = h->fC[k]; int base = o->f30; if (fl & 2) return ((S34*)p.b)[p.a - 1].x + base; return ((S28*)p.b)[p.a - 1].x + base; }',
       'int func_088E5A30(O* o, H* h, int k){ short fl = h->flags; P2 p = h->fC[k]; if (fl & 2) return ((S34*)p.b)[p.a - 1].x + o->f30; return ((S28*)p.b)[p.a - 1].x + o->f30; }']
CANDS['func_088E5A30'] = [S + X + v for v in b5a]
