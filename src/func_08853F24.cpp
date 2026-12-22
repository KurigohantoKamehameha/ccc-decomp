extern "C" {
struct Data { char pad0[0x1B90]; int f1B90; char pad1B94[0x6C]; };
struct Unit { Data* f0; char pad4[0x14]; int f18; };
struct Battle { char pad0[0x54]; unsigned int f54; char pad58[0x64]; int fBC; char padC0[0x34]; Unit* units[4]; };
int Chara_GetKind(Data *);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline bool Has(Unit **u, int i) { bool r = At(u, i) != 0; return r; }
inline int Nine(Battle *b) { int r = 9; if ((b->f54 & 8) && b->fBC != 1) r = 4; return r; }
inline int Rest(Battle *b, int q, Data *d) {
    int r = 7; if (q != 0x28) { r = 8; if (q != 0x27) { if (d->f1B90 == 0x43 || d->f1B90 == 0x45) r = 9; else { r = 0; if (!(b->f54 & 8) || b->fBC == 1) r = 1; } } } return r;
}
inline int Rm(Battle *b, int q, Data *d) { int r;     if (q == 0x21) r = 0;
    else if (q == 0x2D || q == 0x15) r = 10;
    else if (q == 0x18 || q == 0x20 || q == 0x22 || q == 0x23 || q == 0x25 || q == 0x2A || q == 0x2B || q == 0x2C || q == 0x2E || q == 0x1F) r = Nine(b);
    else r = Rest(b, q, d);
return r; }
inline int Main(Battle *b, int q, Data *d) {
    int r;
    if (q == 0x2F) r = 4; else if (q == 0x19) r = 2; else if (q == 0x18 && d->f1B90 == 0x67) r = 4; else r = Rm(b, q, d);
    return r;
}
inline int Def(int q) { int r = 2; if (q == 0x5C || q == 0x5D || q == 0x5E || q == 0x5F || q == 0x60) r = 3; return r; }
inline int Both(Battle *b, int *k, Data *d) {
    int c = k[2]; if ((c == 2 && k[3] == 3) || (k[3] == 2 && c == 3)) return 6;
    if (k[0] == 0x1E && k[1] == 0x20 && c == 0xB) return 6;
    if (k[0] == 0x2F || k[1] == 0x2F) return 1;
    return Main(b, k[1], d);
}
int func_08853F24(Battle *b)
{
    int kinds[4];
    Unit **us = b->units;
    Unit *u;
    int k;
    for (int i = 0; i < 4; i++) {
        k = -1;
        if (Has(us, i)) {
            u = At(us, i);
            k = u->f18;
        }
        kinds[i] = k;
    }
    Unit *a = us[0];
    Unit *c = us[1];
    int ka = -1;
    if (a)
        ka = Chara_GetKind(a->f0);
    Data *d = 0;
    int kc = -1;
    if (c) {
        d = c->f0;
        kc = Chara_GetKind(d);
    }
    int r;
    if (!a)
        r = 2;
    else if (ka == 1 && kc == 1)
        r = Both(b, kinds, d);
    else
        r = Def(kinds[1]);
    return r;
}
}
