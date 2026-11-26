X = 'extern "C" '
M = 'struct M { float m[16]; };\n' + X + 'M D_08AAE900[];\n' + X + 'M* D_08A29724;\n' + X + 'void func_088E3204(M*);\n'
OBJ = ('struct Node { char pad[0xC]; Node* fC; };\n'
       'struct Obj { int w[256]; int f400; Node* f404; int f408; Node* f40C; unsigned char b410, b411, b412, b413; float f414; float f418; };\n')
CANDS = {
 'func_088E2C04': [X+'int D_08A2974C;\n'+X+'int sceKernelDelayThread(unsigned int);\n'+X+'int sceKernelDelayThreadCB(unsigned int);\n'+X+'int sceDisplayWaitVblankStartCB(void);\n'+X+'void func_088E2C74(void);\n'
                   +X+'void func_088E2C04(int n){ sceKernelDelayThread(1); while (D_08A2974C < n - 1) sceKernelDelayThreadCB(1); sceDisplayWaitVblankStartCB(); func_088E2C74(); }'],
 'func_088E3078': ['struct S { unsigned char a, b, c; int w4; int f8[1]; };\n'+X+'void func_089970DC(int, int, int);\n'+X+'void func_089970A0(int, int, int, int*);\n'
                   +X+'void func_088E3078(S* s){ func_089970DC(s->a, 1, s->w4); func_089970DC(s->a, 2, s->w4); func_089970DC(s->a, 4, s->w4); func_089970A0(s->a, s->b, s->c, s->f8); }'],
 'func_088E30DC': [X+'void sceGuEnable(int);\n'+X+'void func_0899699C(int);\n'
                   +X+'void func_088E30DC(unsigned char n, unsigned char on){ int s = 0xB; if (n == 1) s = 0xC; else if (n == 2) s = 0xD; else if (n == 3) s = 0xE; if (on) sceGuEnable(s); else func_0899699C(s); }',
                   X+'void sceGuEnable(int);\n'+X+'void func_0899699C(int);\n'
                   +X+'void func_088E30DC(unsigned char n, unsigned char on){ int s; switch (n) { case 1: s = 0xC; break; case 2: s = 0xD; break; case 3: s = 0xE; break; default: s = 0xB; break; } if (on) sceGuEnable(s); else func_0899699C(s); }'],
 'func_088E31A0': [X+'int D_08A2973C, D_08A29740, D_08A29744;\n'+X+'void func_08996DD4(int);\n'+X+'void func_08996DF8(int);\n'+X+'void func_08996DE8(int);\n'
                   +X+'void func_088E31A0(int a, int b, int c){ func_08996DD4(a); D_08A2973C = a; func_08996DF8(b); D_08A29740 = b; func_08996DE8(c); D_08A29744 = c; }'],
 'func_088E32CC': [M+X+'void func_08998B70(M*);\n'+X+'void func_088E32CC(void){ if (D_08A29724 > D_08AAE900) { D_08A29724--; func_088E3204(D_08A29724); } else { M m; func_08998B70(&m); func_088E3204(&m); } }',
                   M+X+'void func_08998B70(M*);\n'+X+'void func_088E32CC(void){ M m; if (D_08A29724 > D_08AAE900) { func_088E3204(--D_08A29724); } else { func_08998B70(&m); func_088E3204(&m); } }'],
 'func_088E3320': [M+X+'void memcpy_fast(void*, const void*, int);\n'+X+'void func_088E3320(M* m){ if (D_08A29724 < D_08AAE900 + 32) { D_08A29724++; memcpy_fast(D_08A29724, m, 0x40); func_088E3204(m); } else { func_088E3204(m); } }',
                   M+X+'void memcpy_fast(void*, const void*, int);\n'+X+'void func_088E3320(M* m){ if (D_08A29724 < D_08AAE900 + 32) { D_08A29724++; memcpy_fast(D_08A29724, m, 0x40); } func_088E3204(m); }'],
 'func_088E3B70': [OBJ+X+'Obj* func_088E3B70(Obj* o){ int i; o->f400 = -1; o->f404 = 0; o->f408 = 0; o->f40C = 0; o->b410 = 1; o->b411 = 1; o->b412 = 0; o->b413 = 0xF; o->f414 = 0.0f; o->f418 = 0.1f; for (i = 0; i < 256; i++) o->w[i] = 0; return o; }',
                   OBJ+X+'Obj* func_088E3B70(Obj* o){ int i; o->f400 = -1; o->f404 = 0; o->f408 = 0; o->f40C = 0; o->b410 = 1; o->b411 = 1; o->b412 = 0; o->b413 = 0xF; o->f418 = 0.1f; o->f414 = 0.0f; for (i = 0; i < 256; i++) o->w[i] = 0; return o; }'],
 'func_088E3C04': ['struct H { unsigned short h0, h2; int pad[2]; void* fC; };\nstruct Src { int pad[3]; H* fC; };\nstruct Obj { int w[256]; int f400; int f404; void* f408; Src* f40C; };\n'+X+'void* memcpy(void*, const void*, unsigned int);\n'
                   +X+'void func_088E3C04(Obj* o, Src* s){ H* h; o->f40C = s; o->f408 = s->fC->fC; h = s->fC; if (h && h->h0 >= 3 && h->h0 < 4) memcpy(o, h->fC, h->h2 * 4); }'],
 'func_088E3C8C': [OBJ+X+'void func_088F1748(Node*, int, int, int, int);\n'
                   +X+'void func_088E3C8C(Obj* o){ Node* p = o->f40C; if (!p) return; if (o->f414 >= 1.0f) o->f414 -= 1.0f; o->f414 += o->f418; if (o->f414 < 1.0f) return; if (!p->fC) return; o->f404 = p->fC->fC; p->fC->fC = (Node*)o; func_088F1748(o->f40C->fC, o->b410, o->b411, o->b413, o->b412); o->f40C->fC->fC = o->f404; }'],
 'func_088E3EAC': ['struct E { short id; short a, b; };\nstruct T { int n; E e[1]; };\n'+X+'T* func_088E3EA4(void*);\n'
                   +X+'int func_088E3EAC(void* a, short id){ int i; T* t = func_088E3EA4(a); if (t) { for (i = 0; i < t->n; i++) { if (t->e[i].id == id) return i; } } return -1; }'],
 'func_088E4048': ['struct Node { void* data; Node* prev; Node* next; };\nstruct List { int a, b, c; };\nstruct Pool { int n; int sz; List list; };\n'+X+'void* func_088E19DC(unsigned int);\n'+X+'void func_088E418C(List*);\n'+X+'void func_088E41B8(List*, Node*);\n'
                   +X+'Pool* func_088E4048(int sz, int n){ int i; Node* nd; Pool* p = (Pool*)func_088E19DC((sz + 0xC) * n + 0x14); func_088E418C(&p->list); p->n = n; p->sz = sz; nd = (Node*)(p + 1); for (i = 0; i < n; i++) { nd->data = nd + 1; func_088E41B8(&p->list, nd); nd = (Node*)((char*)nd + sz + sizeof(Node)); } return p; }',
                   'struct Node { void* data; Node* prev; Node* next; };\nstruct List { int a, b, c; };\nstruct Pool { int n; int sz; List list; };\n'+X+'void* func_088E19DC(unsigned int);\n'+X+'void func_088E418C(List*);\n'+X+'void func_088E41B8(List*, Node*);\n'
                   +X+'Pool* func_088E4048(int sz, int n){ int i; Node* nd; Pool* p = (Pool*)func_088E19DC((sz + 0xC) * n + 0x14); func_088E418C(&p->list); p->n = n; p->sz = sz; nd = (Node*)(p + 1); for (i = 0; i < n; i++) { nd->data = nd + 1; func_088E41B8(&p->list, nd); nd = (Node*)((char*)nd + sz) + 1; } return p; }'],
 'func_088E4118': ['struct Node { void* data; };\nstruct P { int n; int sz; int s8; Node* first; };\n'+X+'void func_088E41D0(Node*);\n'
                   +X+'void* func_088E4118(P* p){ if (p) { Node* n = p->first; if (n != (Node*)&p->s8) { void* d = n->data; func_088E41D0(n); return d; } } return 0; }'],
 'func_088E4210': [X+'unsigned int strlen(const char*);\n'+X+'char* func_088E4210(const char* s, char* d){ int n = strlen(s); int i; for (i = 0; i < n; i++) { char c = s[i]; if (c == 0x2E) break; d[i] = c; } d[i] = 0; return d; }',
                   X+'unsigned int strlen(const char*);\n'+X+'char* func_088E4210(const char* s, char* d){ int n = strlen(s); int i; for (i = 0; i < n; i++) { if (s[i] == 0x2E) break; d[i] = s[i]; } d[i] = 0; return d; }'],
}
