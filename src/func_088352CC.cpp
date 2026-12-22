struct Unit { int f0; char p[0x11C]; int f120; char q[0x18]; int f13C; unsigned int f140; char r[8]; int f14C; char t[0x1214]; int f1364[4]; bool Has(unsigned int m) const { return (f140 & m) != 0; } void Fold() { int d = f13C; f13C = 0; f120 += d; } };
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct Sd { int cmd[6]; char p18[0x18]; unsigned char f30[6], f36[6], f3C[6], f42[6]; int f48, f4C, f50; char p54[0x64]; int fB8; char pBC[5]; unsigned char fC1[6]; char pC7[9]; int fD0; int fD4; int fD8; int fDC[6]; int fF4; int fF8; int fFC[4]; };
struct Battle { char p[0xF4]; Ls l; Sd side[2]; char q[8]; int f324; char r[0xE0]; int f408[6]; };
extern "C" { int func_08826B4C(int); void *memset(void *, int, int); int rand(void); void func_0884E00C(Battle *, int); }
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } bool Roll(int p) { return Next() % 100 <= p; } };
extern "C" void func_088352CC(Battle *b)
{
    Ls &l = b->l;
    b->f324 = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            b->side[i].cmd[j] = 0;
            b->side[i].fC1[j] = 0;
            b->side[i].f30[j] = 0;
            b->side[i].f36[j] = 0;
            b->side[i].fDC[j] = 0;
            b->side[i].f3C[j] = 0;
            b->side[i].f42[j] = 0;
        }
        b->side[i].fD8 = 0;
        b->side[i].fD0 = 0;
        int n = 0;
        int has = l.At(i) != 0;
        if (has) {
            Unit *u = l.At(i);
            n = func_08826B4C(u->f0);
        }
        b->side[i].fF4 = n;
        b->side[i].f48 = 0;
        b->side[i].f4C = 6;
        b->side[i].f50 = 0;
        b->side[i].fB8 = 0;
        b->side[i].fFC[0] = -1;
        b->side[i].fFC[1] = -1;
        b->side[i].fFC[2] = -1;
        b->side[i].fFC[3] = -1;
        b->side[i].fF8 = -1;
    }
    for (int i = 0; i < 4; i++) {
        Unit *u = l.At(i);
        if (u) {
            u->Fold();
            memset(u->f1364, 0, 0x10);
            if (i < 2 && u->Has(8)) {
                int p = u->f14C;
                Rn g;
                for (int j = 0; j < 6; j++)
                    b->side[i].f3C[j] = g.Next() % 100 <= p;
            } else if (i == 0 && u->Has(0x40))
                func_0884E00C(b, u->f14C);
        }
    }
    for (int i = 0; i < 6; i++)
        b->f408[i] = -1;
}
