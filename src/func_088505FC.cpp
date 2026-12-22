struct Unit { int f0; int *f4; char p[0x10]; int f18; char q[0x108]; int f124; char r[0x101C]; int f1144; char t[0x158]; int f12A0; };
struct Side { char p[0xB8]; int fB8; char q[0x50]; };
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct Battle { char p[0x54]; int f54; char q[0x90]; int fE8; char r[8]; Ls l; Side sides[2]; bool Flag(int m) { return (f54 & m) != 0; } };
extern "C" { Battle *Battle_Get(void); float func_08826FE4(int); int func_088285D0(int, int, int, int); }
extern "C" bool func_088505FC(int i)
{
    Battle *b = Battle_Get();
    if (!b) return 0;
    bool r = 1; if (i == 0) {
        Unit *u = b->l.At(i);
        if (!u) r = 0;
        else {
            int turn = b->fE8 + 1;
            bool lock = b->Flag(0x80) || b->Flag(0x100);
            Side *sd = b->sides; int busy = (i + sd)->fB8 != 0;
            bool idle = !(u->f12A0 | busy);
            Ls &l = b->l; Unit *e = l.u[1];

            switch (u->f18) {
            case 0x11: if (e->f18 == 0x97) r = idle; else r = (turn > 3 && idle) ? !lock : 0; break;
            case 0x12: if (e->f18 == 0x97) r = idle; else r = (u->f1144 > 5 && u->f1144 != 10 && !busy && idle) ? !lock : 0; break;
            case 0x13: if (e->f18 == 0x97) r = idle; else r = (u->f124 > 8 && !busy && idle) ? !lock : 0; break;
            case 0x14: bool q = idle; if (e->f18 != 0x97) { int low = (turn > 4 && u->f4 && func_08826FE4(*u->f4) < 30.0f) ? 1 : 0; q = low & !busy & (idle != 0); } r = q; break; case 0x26: { int low = func_08826FE4(u->f0) <= 50.0f; r = low & !busy & (idle != 0); break; }

            }
        }
        if (r) r = func_088285D0(u->f0, 10, 1, 0) != -1;
    }
    return r;
}
