struct __attribute__((aligned(16))) M4 { float m[4][4]; };
struct Mdl { char p0[0x40]; float x, y, z; char p4C[0x90 - 0x4C]; short flags; short ids[32]; };
struct Grp { char p0[8]; short ids[0x21]; unsigned char f4A, n; };
struct Obj { char p0[0xE0]; char list[8]; };
struct Node { char p0[0x40]; M4 m; char p80[0x1A4 - 0x80]; void *link; char p1A8[0x23C - 0x1A8]; signed char f23C, f23D; short id; };
extern "C" {
M4 func_0883BD54(Mdl *);
void func_08943BC8(void);
void func_08943B78(Mdl *);
Grp *func_089556BC(int);
Obj *func_089439E8(int);
Node *func_0894D2C0(void *);
Node *func_0894D320(void *);
void func_08998B90(M4 *, const M4 *);
M4 *func_0894D86C(int);
void func_089482FC(void *, float, float, float);
void func_08948334(void *, M4 *);
void func_089483A8(void *);
void func_08941524(Obj *);
int func_0895B584(Mdl *mdl) {
    if (!mdl) return 1;
    M4 a = func_0883BD54(mdl);
    func_08943BC8();
    func_08943B78(mdl);
    int changed = 0;
    for (int i = 0; i < 32; i++) {
        Grp *g = func_089556BC(mdl->ids[i]);
        if (!g) continue;
        for (int j = 0; j < g->n; j++) {
            Obj *o = func_089439E8(g->ids[j]);
            if (!o) continue;
            for (Node *q = func_0894D2C0(o->list); q; q = func_0894D320(o->list)) {
                M4 b;
                if (q->f23C & 2) continue;
                if (q->f23D & 0x10) {
                    q->f23D |= 0x40;
                    q->m = a;
                }
                func_08998B90(&b, &q->m);
                M4 *n = func_0894D86C(q->id);
                if (n && (q->f23D & 0x40)) {
                    n->m[3][0] = n->m[3][0] - mdl->x + b.m[3][0];
                    n->m[3][1] = n->m[3][1] - mdl->y + b.m[3][1];
                    n->m[3][2] = n->m[3][2] - mdl->z + b.m[3][2];
                    if (q->link) {
                        func_089482FC(q->link, n->m[3][0], n->m[3][1], n->m[3][2]);
                        func_08948334(q->link, n);
                        func_089483A8(q->link);
                    }
                    changed = 1;
                }
            }
            if (changed) func_08941524(o);
        }
    }
    mdl->x = a.m[3][0];
    mdl->y = a.m[3][1];
    mdl->z = a.m[3][2];
    mdl->flags |= 0x40;
    return 1;
}
}
