extern "C" {
struct Unit { int f0; int f4; Unit *f8; char pC[8]; int f14; char p18[0x1234]; int f124C, f1250, f1254; int Id() { return f14; } };
struct In { int v[4]; int Part() const { int r = -1; if (v[1] >= 0 && v[2] >= 0) r = 0x1F400CE; else if (v[3] >= 0) r = 0x1F400CA; return r; } };
struct Ent { int f0, f4, f8, fC, f10; };
struct Hud { char p0[0x480]; int f480; char p484[0x29C]; int *Bp() { return &f720; } int f720, f724, f728; char p72C[0x16C]; Ent e[2]; inline int Cc(int i) { Ent *p = e; return p[i].fC; } };
struct Side { char p0[0xD0]; int fD0, fD4; char pD8[0x20]; int fF8; In in; In Get() const { return in; } };
struct Battle { char pad0[0xF4]; Unit* units[4]; Side side[2]; char pad31C[0x8]; int f324; char pad328[0x4]; unsigned int f32C; char pad330[0x2C]; int f35C; char pad360[0x20]; int f380; int f384; char pad388[0x58]; Hud* f3E0; char pad3E4[0x1C]; bool IsTurn(int i) const { return side[i].fF8 == f324; } };
extern char D_089B08C8[1], D_089B08D4[1];
void func_088673F8(Unit *, int, int, void *);
void func_08850044(Battle *, int);
void func_0884E0B4(Battle *, int);
void func_08806AC8(int);
void Var_AddClamp(int, int, void *, int);
void func_0883E2B4(Battle *, int, In *);
int SkillData_Get1A(int);
void func_0884DC30(Battle *, void *);
void func_0886A2D0(Unit *, int, int, void *);
void func_08856834(int *, int, int, int);
void Layout_ShowPartNamed(int *, char *, bool);
void Layout_SetPartNamed(int *, char *, int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
struct Act { int v[4]; int Part() const { if (v[1] >= 0 && v[2] >= 0) return 0x1F400CE; if (v[3] >= 0) return 0x1F400CA; return -1; } int Part2() { Act *p = this; int r = -1; if (p->v[1] >= 0 && p->v[2] >= 0) r = 0x1F400CE; else if (p->v[3] >= 0) r = 0x1F400CA; return r; } };
inline int Part(Act a) { Act *p = &a; int r = -1; if (p->v[1] >= 0 && p->v[2] >= 0) r = 0x1F400CE; else if (p->v[3] >= 0) r = 0x1F400CA; return r; }
inline In Id(In a) { return a; }
struct A { int k; int v1, v2, v3; };
inline A GA(Battle *b, int i) { return *(A *)&b->side[i].in; }
inline bool On(Battle *b) { return (b->f32C & 8) != 0; }
inline Act Get(Battle *b, int i) { Act a = *(Act *)&b->side[i].in; return a; }
void func_0883B434(Battle *b)
{
    for (int i = 0; i < 4; i++) {
        Unit *u = At(b->units, i);
        if (u) {
            if (i == 0)
                func_088673F8(u, 1, 4, 0);
            if (i >= 2 && i < 4)
                func_08850044(b, i);
            u->f124C = 0;
            u->f1250 = 0;
            u->f1254 = 0;
        }
    }
    Unit *m, *n2;
    for (int i = 0; i < 2; i++) {
        m = At(b->units, i);
        Unit *n = m->f8;
        if (n) {
            int id = n->f14;
            int other = i == 0;
            if (b->side[i].fF8 == b->f324) {
                int done = 0;
                if (i == 1)
                    func_0884E0B4(b, b->f324);
                int c = b->side[i].in.v[0];
                if (c >= 0 && c < 2) {
                    if (c == 0 && i == 0)
                        func_08806AC8(1);
                    else if (c == 1 && i == 0)
                        Var_AddClamp(0x51, 1, 0, 0x98967F);
                    func_0883E2B4(b, id, &b->side[i].in);
                    if (b->side[i].in.v[0] == 1 && SkillData_Get1A(b->side[i].in.v[3])) {
                        Hud *h = b->f3E0;
                        if (h->Cc(other) != -1) {
                            h->e[other].f4 = -1;
                            h->e[other].f8 = 0;
                            h->e[other].fC = 2;
                            func_0884DC30(b, 0);
                            b->f384 = 0;
                            b->side[other].fD4 = 0;
                            b->side[other].fD0 = 0;
                            b->f380 = -1;
                        }
                    }
                    done = 1;
                    b->side[i].in.v[0] = -1;
                }
                if (done) {
                    func_0886A2D0(At(b->units, id), -1, 3, 0);
                    b->f35C = i;
                    break;
                }
            }
        }
    }
    Hud *h = b->f3E0;
    if (h && h->f720 < 0) {
        if (On(b)) {
            int i = b->f35C;
            int part = -1;
            const A &q = GA(b, i);
            if (q.v1 >= 0 && q.v2 >= 0)
                part = 0x1F400CE;
            else if (q.v3 >= 0)
                part = 0x1F400CA;
            if (i != -1 && part != -1) {
                int kind = 3;
                func_08856834(&h->f720, kind, i, part);
                if (i == 0) {
                    Layout_ShowPartNamed(&b->f3E0->f480, D_089B08C8, 1);
                    Layout_ShowPartNamed(&b->f3E0->f480, D_089B08D4, 0);
                    Layout_SetPartNamed(&b->f3E0->f480, D_089B08C8, b->f3E0->f728);
                } else if (i == 1) {
                    Layout_ShowPartNamed(&b->f3E0->f480, D_089B08D4, 1);
                    Layout_ShowPartNamed(&b->f3E0->f480, D_089B08C8, 0);
                    Layout_SetPartNamed(&b->f3E0->f480, D_089B08D4, b->f3E0->f728);
                }
            }
        }
    }
}
}
