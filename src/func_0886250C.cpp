struct Actor;
extern "C" void Flag_Split(unsigned int, int *, int *);
struct Flags { unsigned int w[3]; bool Has(int k) const { int q, r; Flag_Split(k, &q, &r); return (w[q] & (1 << r)) != 0; } };
struct Unit { Actor *act; Unit *f4, *f8; char pC[8]; int f14; char p18[0x128]; unsigned int f140; char p144[0x3C]; Flags fl[7]; char p1D4[0xF70]; int f1144; char p1148[0x158]; int f12A0; bool HasF(int n, int k) const; bool AnyF(int k) const; int CntA() const; int CntB() const; int CntC() const; void Add(int i, int &c) const; bool AnyG(int k) const; const Flags *Fl(int i) const { const Flags *p = fl; return &p[i]; } };
struct Side { char p0[0x18]; int f18[6]; char p30[0x97]; unsigned char fC7[6]; char pCD[0x3F]; int Id(int i) const { const int *p = f18; return p[i]; } unsigned char On(unsigned int i) const { return fC7[i]; } };
struct Battle { char p0[0x54]; int f54; char p58[0x6C]; int fC4; char pC8[0x20]; int fE8; char pEC[0x18]; Side f104[2]; const Side &At(int i) const { const Side *p = f104; return p[i]; } bool Is(int m) const { return (f54 & m) != 0; } };
extern "C" { Battle *Battle_Get(void); float func_08826FE4(Actor *); float func_0882757C(Actor *); void Flag_Split(unsigned int, int *, int *); bool func_088701D4(Unit *, int); int func_08861A80(int); }
inline bool HasA(const Flags *f, int n, int k) { int q, r; Flag_Split(k, &q, &r); return (f[n].w[q] & (1 << r)) != 0; }
inline bool Has(const Flags *f, int k) { int q, r; Flag_Split(k, &q, &r); return (f->w[q] & (1 << r)) != 0; }
inline bool Unit::HasF(int n, int k) const { const Flags *f = fl; int q, r; Flag_Split(k, &q, &r); return (f[n].w[q] & (1 << r)) != 0; }
inline bool Unit::AnyF(int i) const { for (int k = 0; k < 7; k++) { if (Has(&fl[k], i)) return true; } return false; }
inline bool Unit::AnyG(int i) const { const Flags *p = fl; for (int k = 0; k < 7; k++) { if (Has(p + k, i)) return true; } return false; }
inline bool Get(const Flags *f, int q, int r) { return (f->w[q] & (1 << r)) != 0; }
inline const Flags *At(const Flags *f, int n) { return f + n; }
inline bool K1(const Unit *u, int n, int k) { int q, r; Flag_Split(k, &q, &r); return Get(&u->fl[n], q, r); }
inline int Unit::CntA() const { int c = 0; for (int i = 0; i < 35; i++) { for (int k = 0; k < 7; k++) { if (K1(this, k, i)) { c++; break; } } } return c; }
inline int Unit::CntB() const { int c = 0; for (int i = 0; i < 35; i++) { const Flags *p = fl; for (int k = 0; k < 7; k++, p++) { if (Has(p, i)) { c++; break; } } } return c; }
inline int Unit::CntC() const { const Flags *f = fl; int c = 0; for (int i = 0; i < 35; i++) { for (int k = 0; k < 7; k++) { if (Has(&f[k], i)) { c++; break; } } } return c; }
inline void Unit::Add(int i, int &c) const { for (int k = 0; k < 7; k++) { if (Has(&fl[k], i)) { c++; break; } } }
extern "C" bool func_0886250C(Unit *u, int type, int n) {
    Battle *b = Battle_Get();
    if (b == 0) return 0;
    bool r = false;
    Actor *o0 = u->f8 ? u->f8->act : 0;
    Unit *t = u->f4;
    Actor *o = o0;
    Actor *ta = t ? t->act : 0;
    switch (type) {
    case 0x0: r = true; break;
    case 0x1: r = func_08826FE4(u->act) <= 25.0f; break;
    case 0x2: r = func_08826FE4(u->act) <= 50.0f; break;
    case 0x3: r = func_08826FE4(u->act) >= 51.0f; break;
    case 0x4: r = func_0882757C(u->act) == 100.0f; break;
    case 0x5: r = func_0882757C(u->act) >= 75.0f; break;
    case 0x6: r = func_0882757C(u->act) >= 50.0f; break;
    case 0x7: r = func_0882757C(u->act) >= 25.0f; break;
    case 0x8: r = o && func_0882757C(o) == 100.0f; break;
    case 0x9: r = o && func_0882757C(o) >= 75.0f; break;
    case 0xa: r = o && func_0882757C(o) >= 50.0f; break;
    case 0xb: r = o && func_0882757C(o) >= 25.0f; break;
    case 0xc: r = u->f140 != 0; break;
    case 0xd: r = t->f140 != 0; break;
    case 0xe: r = b->fC4 >= 0x48; break;
    case 0xf: r = b->fC4 >= 0x24; break;
    case 0x10: r = b->fC4 >= 0x12; break;
    case 0x11: r = b->fC4 < 0x12; break;
    case 0x19: r = !b->Is(8); break;
    case 0x1a: r = b->Is(8); break;
    case 0x1b: r = b->fE8 + 1 == n; break;
    case 0x1c: r = (b->fE8 + 1) % n == 0; break;
    case 0x1d: r = (b->fE8 + 1) % n == 1; break;
    case 0x1e: r = (b->fE8 + 1) % n == 2; break;
    case 0x1f: r = (b->fE8 + 1) % n == 3; break;
    case 0x20: r = (b->fE8 + 1) % n == 4; break;
    case 0x21: r = (b->fE8 + 1) % n == 5; break;
    case 0x34: r = (b->fE8 + 1) % n == 6; break;
    case 0x35: r = (b->fE8 + 1) % n == 7; break;
    case 0x36: r = (b->fE8 + 1) % n == 8; break;
    case 0x37: r = (b->fE8 + 1) % n == 9; break;
    case 0x22: r = b->fE8 + 1 >= n; break;
    case 0x23: r = func_08826FE4(u->act) <= (float)n; break;
    case 0x24: r = func_08826FE4(u->act) > (float)n; break;
    case 0x25: if (n >= 0 && n < 7) { int c = 0; for (int i = 0; i < 35; i++) { if (HasA(u->fl, n, i)) c++; } r = c > 0; } break;
    case 0x26: if (n >= 0 && n < 7) { int c = 0; for (int i = 0; i < 35; i++) { if (HasA(u->fl, n, i)) c++; } r = c < 1; } break;
    case 0x27: r = func_088701D4(u, n); break;
    case 0x28: r = !func_088701D4(u, n); break;
    case 0x29: { int id = func_08861A80(n); for (int i = 0; i < 6; i++) { if (b->At(u->f14).Id(i) == id && b->At(u->f14).On(i)) { r = true; break; } } } break;
    case 0x2a: { r = true; int id = func_08861A80(n); for (int i = 0; i < 6; i++) { if (b->At(u->f14).Id(i) == id && b->At(u->f14).On(i)) { r = false; break; } } } break;
    case 0x2b: r = u->f12A0 == 0; break;
    case 0x2c: r = func_08826FE4(ta) <= (float)n; break;
    case 0x2d: r = func_08826FE4(ta) > (float)n; break;
    case 0x2e: { int c = t->CntA(); r = c >= n; } break;
    case 0x2f: r = func_088701D4(t, n); break;
    case 0x30: switch (n) { case 1: r = func_088701D4(t, 5); break; case 2: r = func_088701D4(t, 6); break; case 3: r = func_088701D4(t, 7); break; case 4: r = func_088701D4(t, 8); break; } break;
    case 0x31: switch (n) { case 1: r = !func_088701D4(t, 5); break; case 2: r = !func_088701D4(t, 6); break; case 3: r = !func_088701D4(t, 7); break; case 4: r = !func_088701D4(t, 8); break; } break;
    case 0x3b: case 0x3c: case 0x3d: { unsigned int c = 0; if (func_088701D4(t, 5)) c = 1; if (func_088701D4(t, 6)) c++; if (func_088701D4(t, 7)) c++; if (func_088701D4(t, 8)) c++; if (type == 0x3b) r = (int)c >= n; else if (type == 0x3c) r = (int)c <= n; else if (type == 0x3d) r = n == c; break; }
    case 0x32: for (int i = 0; i < 6; i++) { if (b->At(t->f14).Id(i) == 0x20) { r = true; break; } } break;
    case 0x33: r = func_088701D4(t, 5) && func_088701D4(t, 6) && func_088701D4(t, 7) && func_088701D4(t, 8); break;
    case 0x38: r = u->f12A0 >= n; break;
    case 0x39: r = u->f12A0 <= n; break;
    case 0x3a: r = u->f12A0 == n; break;
    case 0x3e: r = u->f1144 <= n; break;
    case 0x3f: r = u->f1144 > n; break;
    default: r = false; break;
    }
    return r;
}
