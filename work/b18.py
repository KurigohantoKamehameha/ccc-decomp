X = 'extern "C" '
M = ('struct E32 { int w[7]; short h1C; short h1E; };\nstruct E48 { int w[12]; };\n'
     'struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };\n'
     'struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; };\n')
L = 'struct Node { void* data; Node* next; };\nstruct Lst { int a; Node* first; };\nstruct Ob { char pad[0x50]; Lst list; };\n'
def find(cond, sig='int id'):
    return M + X + 'E96* FN(Mdl* m, %s){ int i; for (i = 0; i < m->nC; i++) { E96* e = &m->e18[i]; if (%s) return e; } return 0; }' % (sig, cond)
CANDS = {
 'func_088F3320': [X + 'void func_088F3320(void){ }'],
 'func_088F3584': ['struct O { char pad[0x160]; char m160[0x80]; char m1E0[4]; };\n' + X + 'void func_088F3620(O*, void*);\n' + X + 'void func_088F5740(void*, void*, void*, int, float);\n'
                   + X + 'void func_088F3584(O* o, void* a, float t){ func_088F3620(o, a); func_088F5740(a, o->m1E0, o->m160, 1, t); }'],
 'func_088F5A40': [M + X + 'int func_088F5A40(Mdl* m){ if (m) return m->n4; return 0; }'],
 'func_088F5A58': [M + X + 'int func_088F5A58(Mdl* m){ if (m) return m->n8; return 0; }'],
 'func_088F5A70': [M + X + 'int func_088F5A70(Mdl* m){ if (m) return m->nC; return 0; }'],
 'func_088F5A88': [M + X + 'E32* func_088F5A88(Mdl* m, int i){ if (i < m->n4) return &m->e10[i]; return 0; }'],
 'func_088F5AB0': [M + X + 'int func_088F5AB0(Mdl* m, int i){ if (i < m->n4) return m->e10[i].h1C; return 0; }'],
 'func_088F5ADC': [M + X + 'int func_088F5ADC(Mdl* m, int i){ if (i < m->n4) return m->e10[i].h1E; return 0; }'],
 'func_088F5B08': [M + X + 'E48* func_088F5B08(Mdl* m, int i){ if (i < m->n8) return &m->e14[i]; return 0; }'],
 'func_088F5B34': [M + X + 'E96* func_088F5B34(Mdl* m, int i){ if (i < m->nC) return &m->e18[i]; return 0; }'],
 'func_088F5B60': [find('(e->f2C & 0x40) && e->f28 == id').replace('FN', 'func_088F5B60')],
 'func_088F5BC0': [find('!(e->f2C & 0x40) && (short)e->f28 == id').replace('FN', 'func_088F5BC0'),
                   find('!(e->f2C & 0x40) && (short)e->f28 == id', 'short id').replace('FN', 'func_088F5BC0'),
                   find('!(e->f2C & 0x40) && (short)(e->f28 & 0xFFFF) == id').replace('FN', 'func_088F5BC0')],
 'func_088F5C2C': [find('e->f50 != -1 && !(e->f2C & 0x40) && id == (short)e->f50').replace('FN', 'func_088F5C2C'),
                   find('e->f50 != -1 && !(e->f2C & 0x40) && id == (short)e->f50', 'short id').replace('FN', 'func_088F5C2C')],
 'func_088F5CA0': [find('!(e->f2C & 0x40) && (e->f28 >> 16) == id').replace('FN', 'func_088F5CA0')],
 'func_088F5E7C': [X + 'void func_0890C958(void*);\n' + X + 'void func_088F5E7C(void* p){ if (p) func_0890C958(p); }'],
 'func_088F5EA0': [M + X + 'void* func_088E19DC(unsigned int);\n' + X + 'void* func_088F5EA0(Mdl* m){ if (m) return func_088E19DC(m->n8 * 4); return 0; }'],
 'func_088F5ED8': [X + 'void func_088E1B68(void*);\n' + X + 'void func_088F5ED8(void* p){ if (p) func_088E1B68(p); }'],
 'func_088F5EFC': [L + X + 'void func_088E418C(Lst*);\n' + X + 'void func_088F5EFC(Ob* o){ func_088E418C(&o->list); }'],
 'func_088F5F18': [L + X + 'void func_088F6070(void*);\n' + X + 'void func_088F5F18(Ob* o){ Node* n = o->list.first; while (n != (Node*)&o->list) { void* d = n->data; n = n->next; func_088F6070(d); } }',
                   L + X + 'void func_088F6070(void*);\n' + X + 'void func_088F5F18(Ob* o){ Node* n; for (n = o->list.first; n != (Node*)&o->list; ) { void* d = n->data; n = n->next; func_088F6070(d); } }'],
 'func_088F6040': ['struct F { int f0; unsigned int f4; };\n' + X + 'void func_088F6040(F* o, unsigned char on){ if (o) { if (on) o->f4 |= 2; else o->f4 &= ~2; } }'],
 'func_088F6070': [L + X + 'void func_088E41D0(Lst*);\n' + X + 'void func_088E1B34(void*);\n' + X + 'void func_088F6070(Ob* o){ func_088E41D0(&o->list); func_088E1B34(o); }'],
}
