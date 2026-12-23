#include "game/battle.h"
struct U { char p[0x50]; int f50; char q[0x94]; int fE8; char r[0x1050]; unsigned int f113C, f1140; char t[0x90]; void *l11D4[29]; bool Down() const { return (f1140 & 0x80) != 0; } };
struct Ls { U *u[4]; U *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct Bt { char p[0xF4]; Ls ls; char q[0x22C]; unsigned int f330[4]; };
extern "C" { int func_0884C734(int, int); void func_08841760(U *, int); void func_08840E80(U *);
void List_ClearNoFail_0899EFF8(int *); void List_ClearNoFail_0899F058(void **); void List_ClearNoFail_0899F0B8(void **); void List_ClearNoFail_0899F178(void **); void List_ClearNoFail_0899F298(void **); void List_ClearNoFail_0899F2F8(void **); void List_ClearNoFail_0899F358(void **); void List_ClearNoFail_0899F3B8(void **); void List_ClearNoFail_0899F5F8(void **); void List_ClearNoFail_0899F658(void **); void List_ClearNoFail_0899F6B8(void **); void List_ClearNoFail_0899F7D8(void **); void List_ClearNoFail_0899F598(void **); void List_ClearNoFail_0899F238(void **); void List_ClearNoFail_0899F898(void **); void List_ClearNoFail_0899F8F8(void **); void List_ClearNoFail_0899F958(void **); void List_ClearNoFail_0899F9B8(void **); void List_ClearNoFail_0899FA18(void **); }
extern "C" int func_0884F3B0(Bt *b, int i, int kind, bool effect, bool now, bool mark)
{
    bool ok = true; U *u = b->ls.At(i); int r = 0;
    if (func_0884C734(u->f50, kind)) ok = false;
    if (ok) { func_08841760(u, kind); func_08840E80(u); }
    if (mark) b->f330[i] |= 1;
    if (effect) { if (now) r = 1; else if (!(b->f330[i] & 8)) List_ClearNoFail_0899EFF8(&u->fE8); }
    if (kind == 8) u->f113C |= 2;
    if ((b->f330[i] & 8) || (b->f330[i] & 0x10) || u->Down()) {
        List_ClearNoFail_0899F058(&u->l11D4[1]);
        List_ClearNoFail_0899F0B8(&u->l11D4[2]);
        List_ClearNoFail_0899F178(&u->l11D4[5]);
        List_ClearNoFail_0899F298(&u->l11D4[8]);
        List_ClearNoFail_0899F2F8(&u->l11D4[9]);
        List_ClearNoFail_0899F358(&u->l11D4[10]);
        List_ClearNoFail_0899F3B8(&u->l11D4[11]);
        List_ClearNoFail_0899F5F8(&u->l11D4[17]);
        List_ClearNoFail_0899F658(&u->l11D4[18]);
        List_ClearNoFail_0899F6B8(&u->l11D4[19]);
        List_ClearNoFail_0899F7D8(&u->l11D4[22]);
        List_ClearNoFail_0899F598(&u->l11D4[16]);
        List_ClearNoFail_0899F238(&u->l11D4[7]);
        List_ClearNoFail_0899F898(&u->l11D4[24]);
        List_ClearNoFail_0899F8F8(&u->l11D4[25]);
        List_ClearNoFail_0899F958(&u->l11D4[26]);
        List_ClearNoFail_0899F9B8(&u->l11D4[27]);
        List_ClearNoFail_0899FA18(&u->l11D4[28]);
        if (!u->Down()) List_ClearNoFail_0899F598(&u->l11D4[16]);
    }
    return r;
}
