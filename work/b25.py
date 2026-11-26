X = 'extern "C" '
SK = ('struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };\nstruct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };\n'
      'struct E16 { int a, b, c; unsigned char bC; char pad[3]; };\n'
      'struct E24 { int w[6]; };\nstruct E64 { int w[16]; };\n'
      'struct O { unsigned int f0; Skel* f4; char pad8[0x30 - 8]; float f30; char pad34[0x134 - 0x34]; E64* f134; O* f138; unsigned char b13C; char p13d[3]; E24* f140; char pad144[0x210 - 0x144]; E16* f210; };\n')
CANDS = {
 'func_088FC894': [SK + X + 'E64* func_088FC894(O* o, int i){ if (i < 0) return 0; return &o->f134[i]; }'],
 'func_088FCAD0': [SK + X + 'int func_088FCAD0(O* o, int id){ Skel* s; int i; if (id < 0) return -1; s = o->f4; if (!s) return -1; for (i = 0; i < s->n; i++) { if (s->b[i].id == id) return i; } return -1; }',
                   SK + X + 'int func_088FCAD0(O* o, int id){ Skel* s; int i; Bone* b; int n; if (id < 0) return -1; s = o->f4; if (!s) return -1; b = s->b; n = s->n; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } return -1; }'],
 'func_088FCB30': [SK + X + 'int func_088FCB30(O* o, int i){ Skel* s = o->f4; if (!s) return -1; if (i < 0 || i >= s->n) return -1; return s->b[i].id; }'],
 'func_088FCB7C': [SK + X + 'Bone* func_088FCB7C(O* o, int i){ Skel* s = o->f4; if (s && i >= 0 && i < s->n) return &s->b[i]; return 0; }'],
 'func_088FCBC0': [SK + X + 'int func_088FCAD0(O*, int);\n' + X + 'Bone* func_088FCB7C(O*, int);\n' + X + 'Bone* func_088FCBC0(O* o, int id){ return func_088FCB7C(o, func_088FCAD0(o, id)); }'],
 'func_088FCF98': [SK + X + 'int func_088FCAD0(O*, int);\n' + X + 'void func_088FCBF0(O*, int, int);\n' + X + 'void func_088FCF98(O* o, int id, int x){ if (o->f4) func_088FCBF0(o, func_088FCAD0(o, id), x); }'],
 'func_088FCFEC': [SK + X + 'void func_088FCFEC(O* o, float f){ o->f30 = f; }'],
 'func_088FD0A0': [SK + X + 'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; int i; if (!s) return -1; for (i = 0; i < s->n; i++) { if (s->b[i].id == id) return i; } return -1; }',
                   SK + X + 'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; Bone* b; int n; int i; if (!s) return -1; b = s->b; n = s->n; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } return -1; }',
                   SK + X + 'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; if (s) { Bone* b = s->b; int n = s->n; int i; for (i = 0; i < n; i++) { if (b[i].id == id) return i; } } return -1; }'],
 'func_088FD4DC': ['struct S { int a; int f4; };\nstruct T { unsigned int f0; int f4; unsigned char b8; };\n' + X + 'void func_088FEF5C(T*, int);\n' + X + 'void func_088FD4DC(T* t, S* s, unsigned int fl, unsigned char b){ t->b8 = 1; t->f4 = s->f4; t->f0 |= fl; func_088FEF5C(t, b); }'],
 'func_088FD518': ['struct S { char pad[0x88]; int n88; int a8C[32]; char p2[0x148 - 0x10C]; int f148; char p3[0x1A0 - 0x14C]; int f1A0; char p4[0x1B0 - 0x1A4]; int f1B0; };\n' + X + 'void* memcpy(void*, const void*, unsigned int);\n'
                   + X + 'void func_088FD518(S* d, S* s){ memcpy(d->a8C, s->a8C, 0x80); d->n88 = s->n88; d->f148 = s->f148; d->f1A0 = s->f1A0; d->f1B0 = s->f1B0; }'],
 'func_088FD574': [X + 'int func_088FD758(void*);\n' + X + 'int func_088FD5D4(void*, int);\n' + X + 'int func_088FD574(void* o){ return func_088FD5D4(o, func_088FD758(o)); }'],
 'func_088FD5A4': [X + 'int func_088FD69C(void*);\n' + X + 'int func_088FD5D4(void*, int);\n' + X + 'int func_088FD5A4(void* o){ return func_088FD5D4(o, func_088FD69C(o)); }'],
 'func_088FD5D4': [SK + X + 'int func_088F0CC0(E24*);\n' + X + 'int func_088FD5D4(O* o, int i){ if (o->f4 && i >= 0 && i < o->f4->n8) return func_088F0CC0(&o->f140[i]); return 0; }',
                   SK + X + 'int func_088F0CC0(E24*);\n' + X + 'int func_088FD5D4(O* o, int i){ int r = 0; if (o->f4 && i >= 0 && i < o->f4->n8) r = func_088F0CC0(&o->f140[i]); return r; }'],
 'func_088FD62C': [SK + X + 'int func_088F0CC0(E24*);\n' + X + 'int func_088FD62C(O* o, int i){ if (o->f4 && i >= 0 && i < o->f4->n8) return func_088F0CC0(&o->f140[i]); return 0; }',
                   SK + X + 'int func_088F0CC0(E24*);\n' + X + 'int func_088FD62C(O* o, int i){ int r = 0; if (o->f4 && i >= 0 && i < o->f4->n8) r = func_088F0CC0(&o->f140[i]); return r; }'],
 'func_088FD684': [SK + X + 'int func_088FD684(O* o){ if (o->f4) return o->f4->n8; return 0; }', SK + X + 'int func_088FD684(O* o){ int r = 0; if (o->f4) r = o->f4->n8; return r; }'],
 'func_088FDA80': [SK + X + 'void func_088FDA80(O* o, unsigned int m){ o->f0 |= m; }'],
 'func_088FDA90': [SK + X + 'void func_088FDA90(O* o, unsigned int m){ o->f0 &= ~m; }'],
 'func_088FDAA4': [SK + X + 'void func_088FDAA4(O* o, O* p){ o->f138 = p; }'],
 'func_088FDAAC': [SK + X + 'void func_088FDAAC(O* o){ o->b13C = 1; }'],
 'func_088FDAB8': [SK + X + 'void func_088FDAB8(O* o){ o->b13C = 0; }'],
 'func_088FDAC0': [SK + X + 'Bone* func_088FDAC0(O* o, int id){ O* p = o->f138; Skel* s; int i; if (!p) return 0; s = p->f4; if (!s) return 0; for (i = 0; i < s->n; i++) { Bone* q = &s->b[i]; if (q->id == id) return q; } return 0; }',
                   SK + X + 'Bone* func_088FDAC0(O* o, int id){ Skel* s; int i; if (!o->f138) return 0; s = o->f138->f4; if (!s) return 0; for (i = 0; i < s->n; i++) { Bone* q = &s->b[i]; if (q->id == id) return q; } return 0; }'],
 'func_088FDDBC': [SK + X + 'void func_088FDDBC(O* o, int i, unsigned char v){ if (o->f4 && o->f210 && i >= 0 && i < o->f4->f10) o->f210[i].bC = v; }'],
}
