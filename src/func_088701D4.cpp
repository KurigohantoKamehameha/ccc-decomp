struct Actor;
struct Flags { unsigned int w[3]; };
extern "C" { int Chara_GetKind(Actor *); void Flag_Split(unsigned int, int *, int *); }
struct Unit { Actor *act; char p4[0x13C]; unsigned int f140; char p144[0x14]; unsigned int f158; char p15C[0x20]; int f17C; Flags fl[7]; int Cnt(int k) const; bool AnyF(int k) const { return Cnt(k) > 0; } bool A(int m) const { return (f140 & m) != 0; } bool B(int i) const { return (f158 & (1 << i)) != 0; } };
inline bool Get(const Flags *f, int q, int r) { return (f->w[q] & (1 << r)) != 0; }
inline bool K1(const Unit *u, int n, int k) { int q, r; Flag_Split(k, &q, &r); return Get(&u->fl[n], q, r); }
inline int Unit::Cnt(int k) const { int n = 0; for (int i = 0; i < 7; i++) if (K1(this, i, k)) n++; return n; }
extern "C" bool func_088701D4(Unit *u, int kind) {
    bool r = 0;
    if (!(kind > 0 || kind < 58) || !Chara_GetKind(u->act)) return 0;
    switch (kind) {
    case 1: r = u->A(1); break;
    case 2: r = u->A(2); break;
    case 3: r = u->A(4); break;
    case 4: r = u->A(8); break;
    case 47: r = u->A(0x20); break;
    case 52: r = u->A(0x40); break;
    case 5: r = u->B(0); break;
    case 6: r = u->B(1); break;
    case 7: r = u->B(2); break;
    case 8: r = u->B(3); break;
    case 9: r = u->f17C > 0; break;
    case 10: break;
    case 11: r = u->AnyF(0); break;
    case 12: r = u->AnyF(1); break;
    case 13: r = u->AnyF(2); break;
    case 14: r = u->AnyF(3); break;
    case 15: r = u->AnyF(4); break;
    case 20: r = u->AnyF(9); break;
    case 21: r = u->AnyF(10); break;
    case 23: r = u->AnyF(12); break;
    case 24: r = u->AnyF(13); break;
    case 25: r = u->AnyF(14); break;
    case 26: r = u->AnyF(15); break;
    case 27: r = u->AnyF(16); break;
    case 39: r = u->AnyF(17); break;
    case 28: break;
    case 29: r = u->AnyF(19); break;
    case 30: r = u->AnyF(20); break;
    case 31: r = u->AnyF(21); break;
    case 32: r = u->AnyF(22); break;
    case 33: r = u->AnyF(23); break;
    case 34: r = u->AnyF(24); break;
    case 35: r = u->AnyF(25); break;
    case 36: r = u->AnyF(26); break;
    case 37: r = u->AnyF(27); break;
    case 38: r = u->AnyF(28); break;
    case 49: r = u->AnyF(30); break;
    case 51: r = u->AnyF(31); break;
    case 53: r = u->AnyF(32); break;
    case 56: r = u->AnyF(33); break;
    case 50: r = u->AnyF(34); break;
    case 16: r = u->AnyF(5); break;
    case 17: r = u->AnyF(6); break;
    case 18: r = u->AnyF(7); break;
    case 19: r = u->AnyF(8); break;
    case 22: r = u->AnyF(11); break;
    }
    return r;
}
