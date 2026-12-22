struct Unit { void Or(int m) { f1140 |= m; } char pad0[0x18]; int f18; char pad1C[0x34]; int f50; char pad54[0xEC]; unsigned int f140; char pad144[0x14]; unsigned int f158; char pad15C[0x20]; int f17C; char pad180[0xFB8]; int f1138; int f113C; int f1140; char pad1144[0xBC]; int G38() const { return f1138; } int H38() const { int r = f1138; return r; } };
struct Q { void* f0[15]; unsigned char f3C[96]; char pad9C[0x20]; int fBC; unsigned char fC0; bool fC1[15]; int fD0; int fD4; char padD8[0x4]; int fDC[12]; };
struct Ls { Unit *u[4]; int G38(int i) const { return At(i)->f1138; } int H38(int i) const { Unit *p = At(i); return p->f1138; } Unit *Bt(int i) const { Unit *r = 0; if (i >= 0 && i < 4) r = u[i]; return r; } Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct T { int a, b, c; void Set(int x, int y, int z) { a = x; b = y; c = z; } };
struct E { int a, b, c, d, e; void Hit() { b = -1; c = 0; d = 2; } };
struct V { int st, b, c; void Set(int s) { st = s; c = 0; b = 0; } };
struct Vs { V v[2]; int At(int i) const { if (i < 0 || (unsigned int)i >= 2) return 0; return v[i].st; } };
struct Hud { char pad0[0x88C]; T f88C; E f898[2]; char pad8C0[0x30]; V f8F0[2]; };
struct Hx : Hud { const E &Ge(int i) const { return f898[i]; } int Gv(int i) const { if (i < 0 || (unsigned int)i >= 2) return 0; const V &p = f8F0[i]; return p.st; } int Gw(int i) const { return ((const Vs *)f8F0)->At(i); } int Gx(int i) const { return i < 0 || (unsigned int)i >= 2 ? 0 : f8F0[i].st; } void St(int i, int s) { f8F0[i].st = s; f8F0[i].c = 0; f8F0[i].b = 0; } void Hit(int i) { f898[i].b = -1; f898[i].c = 0; f898[i].d = 2; } void One(int a, int b, int c) { f88C.a = a; f88C.b = b; f88C.c = c; } };
struct S { char pad0[0xC8]; int fC8; char padCC[0x20]; int fEC; char padF0[0x4]; Ls fF4; Q f104[2]; char pad31C[0x8]; int f324; char pad328[0x4]; int f32C; int f330[2]; int f338[2]; char pad340[0x8]; int f348; char pad34C[0x2C]; int f378; char pad37C[0x4]; int f380; int f384; char pad388[0x58]; Hx *f3E0; T f3E4[2]; char pad3FC[0xC]; int f408[11]; };
inline bool Bt(unsigned int v, unsigned int b) { return (v & b) != 0; }
extern "C" int rand(void);
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" { extern void *D_08A27468; extern void *g_Sound; int Sound_PlaySeIndex(void *, int, bool, int, int, int);
void func_0882FBE0(void *, int, int); void func_0882D8BC(void *, int); int func_088372C0(int, int); void func_0884F62C(S *, int, int, int); void func_0884DC30(S *, int); void func_08841760(Unit *, int); int func_0884EEBC(S *, int, int); int func_0883734C(int); int func_08837360(int); int func_0884DC28(S *); void func_088575F0(void *); int func_08837338(int); void func_088414D0(Unit *); int func_0884B8A8(void *); int func_0884B8B4(void *); int func_0884B8C0(void *); int func_0884B8CC(void *); int func_0885204C(S *, void **, int, unsigned char *); int func_08851C5C(S *, void **); int func_0884EE44(S *, int, void *, int); void func_08840E80(Unit *); void func_08845964(Unit *); void func_08837B8C(S *); }
struct Hv { Hx *v[256]; }; struct Hw { Hx *h; };
inline void St(S *s, int i, int v) { Hx *h = s->f3E0; h->f8F0[i].st = v; h->f8F0[i].c = 0; h->f8F0[i].b = 0; }
inline unsigned char Lk(const Q *q, int i, int t) { return q[i].f3C[t]; }
inline void SetT(S *s, int i, int a, int b, int c) { s->f3E4[i].a = a; s->f3E4[i].b = b; s->f3E4[i].c = c; }
inline void Se2(int n, bool c) { Sound_PlaySeIndex(g_Sound, n, c, 0, 0x7F, 0x40); }
inline void Se(int n) { Se2(n, 1); }
inline void Draw(S *s) { for (int j = 0; j < 2; j++) { s->f338[j] = 0xF; s->f330[j] |= 0x20; s->f330[j] |= 0x100; } func_0882FBE0(D_08A27468, 0xE, 0); }
inline void Miss(S *s) { for (int j = 0; j < 2; j++) { s->f338[j] = 0xF; s->f330[j] |= 0x400; } func_0882FBE0(D_08A27468, 0xE, 0); }
inline int L39(Ls &l, int i) { Unit *u = l.At(i); return u->f1138; }
inline int PI(S *s, Ls &l, int i) { return func_088372C0(s->f104[i].fBC, L39(l, i)); }
inline void Dn(S *s, bool *done, int i, int v) { done[i] = 1; { Hx *h = ((Hv *)s)->v[0xF8]; h->f8F0[i].st = v; h->f8F0[i].c = 0; h->f8F0[i].b = 0; } Se(0x72); }
inline Unit *Gr(Unit **u, int i) { return u[i]; } inline Unit *Gv(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; } inline Unit *Gw(Ls &l, int i) { return l.u[i]; } inline Unit *Gx(Ls *l, int i) { return l->At(i); }
extern "C" void func_088390BC(S *s)
{
    bool b4 = (s->f348 & 4) != 0, b8 = (s->f348 & 8) != 0, b10 = (s->f348 & 0x10) != 0, b20 = (s->f348 & 0x20) != 0;
    s->f348 = 0;
    if (b8) s->f348 |= 8;
    if (b10) s->f348 |= 0x10;
    if (b20) s->f348 |= 0x20;
    s->f378 = -1; int best = -1;
    if (s->f324 == 0 && Gr(s->fF4.u, 0)) func_0882D8BC(D_08A27468, Gr(s->fF4.u, 0)->f18);
    if (!b4) { if (s->f324 == 0) s->f3E0->One(1, 0, 0); else s->f3E0->One(s->f324 + 1, 0, 0); }
    for (int i = 0; i < 2; i++) {
        Unit *u = s->fF4.At(i);
        if (u) { func_088414D0(u); u->f113C = 0; u->f1140 = 0; }
        s->f104[i].fC0 = 0; s->f330[i] = 0; s->f338[i] = 0;
    }
    bool done[2]; unsigned char any = 0;
    for (int i = 0; i < 2; i++) {
        done[i] = 0;
        Unit *u = s->fF4.At(i);
        if (!u) continue;
        void *c = s->f104[i].f0[s->f324];
        if (u->f17C > 0) Dn(s, done, i, 2);
        else if (Bt(u->f158, 2) && func_0884B8A8(c)) Dn(s, done, i, 3);
        else if ((u->f158 & 1) && func_0884B8B4(c)) Dn(s, done, i, 3);
        else if (Bt(u->f158, 4) && func_0884B8C0(c)) Dn(s, done, i, 3);
        else if (Bt(u->f158, 8) && func_0884B8CC(c)) Dn(s, done, i, 3);
        else if (Bt(u->f140, 8) && Lk(s->f104, i, s->f324)) Dn(s, done, i, 4);
        if (done[i]) {
            any = 1;
            func_08841760(u, 0);
            if (i == 0 && (s->f384 & 1)) { func_0884DC30(s, 0); s->f384 &= ~1; }
            else if (i == 1 && (s->f384 & 2)) { func_0884DC30(s, 0); s->f384 &= ~2; }
            if (s->f3E0->Ge(i).d != -1 && s->f3E0->Ge(i).a != -1) s->f3E0->Hit(i);
        }
    }
    if (any) {
        if (done[0] && done[1]) { best = 2; s->f330[0] |= 2; s->f330[1] |= 2; }
        else for (int i = 0; i < 2; i++) {
            int o = i == 0; if (!done[i]) { int id;
            if (i == 0 && (s->f384 & 1)) { func_0884F62C(s, 0, 0, 0); best = 0; id = s->f104[i].fBC; }
            else if (i == 1 && (s->f384 & 2)) { func_0884F62C(s, 1, 0, 0); best = 1; id = s->f104[i].fBC; }
            else {
                void *cs[2]; cs[i] = s->f104[i].f0[s->f324]; cs[o] = 0;
                unsigned char t = 0; int r = func_0885204C(s, cs, s->f324 - 1, &t);
                if (r == -1) r = func_08851C5C(s, cs);
                if (r != -1) { func_0884F62C(s, i, 0, 1); best = r; id = s->f104[i].fBC; }
                else { best = -1; Miss(s); id = s->f104[i].fBC; }
            }
            if (id == 8) { s->f330[o] |= 0x400; Draw(s); } }
        }
    } else if ((s->f384 & 1) || (s->f384 & 2)) {
        int w = 1; if (s->f384 & 1) w = 0;
        { int z = 0; func_0884F62C(s, w, z, 0); } best = w != 0;
    } else {
        unsigned char q = 0;
        if ((s->f384 & 4) || (s->f384 & 8)) q = 1; else func_0884DC30(s, 0);
        int ids[2]; ids[1] = ids[0] = -1; unsigned char ok = 1;
        for (int i = 0; i < 2; i++) {
            int r = func_0884DC28(s);
            Unit *u = s->fF4.At(i);
            if (q) { s->fEC = 0; r = s->fEC; int x = -1; if (u) x = u->f50; if (x != 4 && x != 0xC && x != 0xD) r = 1; }
            ids[i] = s->f104[i].fBC = func_0884EE44(s, i, s->f104[i].f0[s->f324], r);
            if (!func_0884EEBC(s, i, s->f324)) { s->f330[i] |= 2; if (ok) ok = 0; }
        }
        int r = s->f380;
        if (ok) {
            if (r == -1) {
                void *cs[2]; cs[0] = s->f104[0].f0[s->f324]; cs[1] = s->f104[1].f0[s->f324];
                unsigned char t = 0; r = func_0885204C(s, cs, s->f324 - 1, &t);
                if (r == -1) r = func_08851C5C(s, cs);
            }
        } else r = (s->f330[0] & 2) != 0;
        int same = 0; best = r;
        if (r == -1) Miss(s);
        else if (r == 2) {
            if (ids[0] == 8 && ids[1] == 8) {
                for (int j = 0; j < 2; j++) { s->f338[j] = 0xF; s->f330[j] |= 0x20; }
                func_0882FBE0(D_08A27468, 0xE, 0); func_088575F0(s->f3E0);
            }
            if (ids[0] == 8 || ids[1] == 8) { for (int j = 0; j < 2; j++) s->f330[j] |= 8; }
            else {
                Rn g; int p = g.Next() % 100 + 1; int th = 0x32;
                if (func_0883734C(ids[0]) && func_0883734C(ids[1])) th = 0x14;
                else if (func_08837360(ids[0]) && func_08837360(ids[1])) th = 0x21;
                if (th >= p) same = 1;
                for (int i = 0; i < 2; i++) {
                    int o = i == 0;
                    int a = PI(s, s->fF4, i), b = PI(s, s->fF4, o);
                    if (b < a) s->f338[o] = a - b;
                    if (same) s->f330[i] |= 8;
                    else { { Unit *u = s->fF4.At(i); u->f1140 |= 0x10; } s->f330[i] |= 0x10; }
                }
            }
        }
        else if (r == 3) { { Ls &l = s->fF4; l.u[0]->f1140 |= 0x10; } func_08841760(Gr(s->fF4.u, 0), 0); func_08840E80(Gr(s->fF4.u, 0)); func_08845964(Gr(s->fF4.u, 0)); if (ids[1] == 8) func_08841760(Gr(s->fF4.u, 1), 8); else { func_08841760(Gr(s->fF4.u, 1), 0); s->f330[1] |= 0x80; } }
        else if (r == 5) { { Ls &l = s->fF4; l.u[0]->f1140 |= 0x10; } func_08841760(Gr(s->fF4.u, 0), 0); func_08840E80(Gr(s->fF4.u, 0)); func_08845964(Gr(s->fF4.u, 0)); if (ids[1] != 8) { func_08841760(Gr(s->fF4.u, 1), 0); s->f330[1] |= 2; s->f330[1] |= 4; } }
        else if (r == 4) { { Ls &l = s->fF4; l.u[1]->f1140 |= 0x10; } func_08841760(Gr(s->fF4.u, 1), 0); func_08840E80(Gr(s->fF4.u, 1)); func_08845964(Gr(s->fF4.u, 1)); if (ids[0] == 8) func_08841760(Gr(s->fF4.u, 0), 8); else { func_08841760(Gr(s->fF4.u, 0), 0); s->f330[0] |= 0x80; } }
        else if (r == 6) { { Ls &l = s->fF4; l.u[1]->f1140 |= 0x10; } func_08841760(Gr(s->fF4.u, 1), 0); func_08840E80(Gr(s->fF4.u, 1)); func_08845964(Gr(s->fF4.u, 1)); if (ids[0] != 8) { func_08841760(Gr(s->fF4.u, 0), 0); s->f330[0] |= 2; s->f330[0] |= 4; } }
        else if (r == 7) { s->f330[0] |= 0x200; { Ls &l = s->fF4; l.u[1]->f1140 |= 0x10; } s->f338[0] = func_088372C0(s->f104[1].fBC, Gr(s->fF4.u, 1)->f1138); }
        else if (r == 8) { s->f330[1] |= 0x200; { Ls &l = s->fF4; l.u[0]->f1140 |= 0x10; } s->f338[1] = func_088372C0(s->f104[0].fBC, Gr(s->fF4.u, 0)->f1138); }
        else if (r == 9) { s->f330[0] |= 0x200; { Ls &l = s->fF4; l.u[1]->f1140 |= 0x10; } s->f338[0] = 0x270F; }
        else if (r == 10) { s->f330[1] |= 0x200; { Ls &l = s->fF4; l.u[0]->f1140 |= 0x10; } s->f338[1] = 0x270F; }
        else if (r == 11) { s->f330[0] |= 0x200; { Ls &l = s->fF4; l.u[1]->f1140 |= 0x10; } s->f338[0] = 0x270F; }
        else if (r == 12) { s->f330[1] |= 0x200; { Ls &l = s->fF4; l.u[0]->f1140 |= 0x10; } s->f338[1] = 0x270F; }
        else for (int i = 0; i < 2; i++) {
            if (s->f330[i] & 2) continue;
            if (func_08837338(ids[i])) { s->f330[i] |= 2; continue; }
            if (ids[i] == 0x1F || ids[i] == 0x20) { s->f330[i] |= 2; continue; }
            int o = i == 0;
            if (ok) {
                if (ids[i] == 8 || ids[o] == 8) {
                    if (ids[i] == 8 && i == r) {
                        if ((s->f330[o] & 2) || ids[o] == -1 || func_08837338(ids[o]) || ids[o] == 0x1F || ids[o] == 0x20) Draw(s);
                        else { s->f330[i] |= 0x20; s->f338[i] = PI(s, s->fF4, o) + 9; }
                    } else if (ids[o] == 8 && i != r) { { Unit *u = s->fF4.At(i); u->f1140 |= 0x10; } { Unit *u = s->fF4.At(i); u->f1140 |= 0x80; } }
                } else if (r == 0 || r == 1) {
                    if (i != r) { int a = PI(s, s->fF4, i), b = PI(s, s->fF4, o); int x = 0; if (b >= a) x = (int)((b + b - a) * 0.5f); s->f338[i] = x; }
                }
            } else if (ids[i] == -1 || ids[o] == -1) {
                if (ids[i] == 8 && ids[o] == -1) Draw(s);
                else if (ids[i] == -1) { s->f330[i] |= 2; s->f330[i] |= 4; }
            }
            int w = 0; if (i == r) w = 1;
            if (w) { Unit *u = s->fF4.At(i); u->f1140 |= 0x10; }
        }
        if (q) func_0884DC30(s, 0);
    }
    s->f32C &= ~1;
    int hit = 0;
    for (int i = 0; i < 2; i++) {
        int o = i == 0;
        if (best == i && !(s->f330[i] & 0x100)) {
            int n = s->f104[i].fD0 % 6 + 1; s->f104[i].fD4 = n; int k = n - 1;
            if (n == 1) { SetT(s, i, 1, n, -1); hit = 1; if (s->f3E0->Ge(o).d != -1 && s->f3E0->Ge(o).a != -1) SetT(s, o, 3, -1, -1); }
            else if (n >= 2) { s->f3E4[i].a = 2; s->f3E4[i].b = n; hit = 1; s->f3E4[i].c = k; }
            s->f104[i].fC1[s->f324] = 1; s->f104[i].fD0++;
        } else {bool w = 0; if (best == i) if (s->f330[i] & 0x100) w = 1; s->f104[i].fC1[s->f324] = w; s->f104[i].fD4 = 0; s->f104[i].fD0 = 0;
        }
        if (((Hv *)s)->v[0xF8]->Gw(i) == -1) {
            if ((s->f330[i] & 2) && func_0884B8CC(s->f104[i].f0[s->f324])) { St(s, i, 0); Se(0x72); }
            if (!s->f104[i].f0[s->f324]) St(s, i, 1);
        }
    }
    if (!hit) for (int i = 0; i < 2; i++) {
        if (s->f3E0->Ge(i).d != -1 && s->f3E0->Ge(i).a != -1) {
            if ((s->f104[0].fBC == 8 && s->f104[1].fBC != 0) || (best >= 3 && best < 7)) s->f3E0->Hit(i);
            else SetT(s, i, 3, -1, -1);
        }
    }
    if (best == 0) { s->f104[0].fDC[s->f324] = 2; s->f104[1].fDC[s->f324] = 1; }
    else if (best == 1) { s->f104[0].fDC[s->f324] = 1; s->f104[1].fDC[s->f324] = 2; s->fC8 &= ~1; }
    else if (best == 2) { s->f104[0].fDC[s->f324] = 0; s->f104[1].fDC[s->f324] = 0; s->fC8 &= ~1; }
    else if (best == 3) { s->f104[0].fDC[s->f324] = 2; s->f104[1].fDC[s->f324] = 2; }
    else if (best == 4) { s->f104[0].fDC[s->f324] = 2; s->f104[1].fDC[s->f324] = 2; }
    else if (best == 5) { s->f104[0].fDC[s->f324] = 2; s->f104[1].fDC[s->f324] = 1; }
    else if (best == 6) { s->f104[0].fDC[s->f324] = 1; s->f104[1].fDC[s->f324] = 2; s->fC8 &= ~1; }
    else { s->f104[0].fDC[s->f324] = 0; s->f104[1].fDC[s->f324] = 0; }
    s->f408[s->f324] = best; s->f32C |= 2;
    func_08837B8C(s);
    s->f380 = -1;
}
