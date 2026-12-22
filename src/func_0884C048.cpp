struct Unit { int id; char p[0x14]; int kind; char q[0x11B4 - 0x1C]; int a, b, c, d, e, f, g, h; };
struct Battle { char p[0x54]; unsigned int flags; char q[0xF4 - 0x58]; Unit *units[4]; };
extern "C" { Battle *Battle_Get(void); int func_088505FC(int); int Chara_GetKind(int); int func_08821E40(int); int func_08861BF8(Unit *, int, int, int, int, int, int, int, int); int func_08834964(Battle *, int, int, int); }
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int CanUse(Unit *u) { int ok = 0; if (Chara_GetKind(u->id) == 1 && !func_08821E40(u->kind)) ok = func_08861BF8(u, u->a, u->b, u->c, u->d, u->e, u->f, u->g, u->h); return ok & 0xFF; }
inline int Check(Battle *b, int i) { unsigned char r = 0; Unit *u = At(b->units, i); if (CanUse(u) && func_08834964(b, i, 4, 1) >= 3) r = 1; return r & 0xFF; }
inline int Ck(Battle *b, int i) { int z = 0; if (b->flags & 0x40) {} else { int r; if (i == 0) r = func_088505FC(i); else r = Check(b, i); z = r; } return z; }
extern "C" int func_0884C048(int index)
{
    Battle *b = Battle_Get();
    if (!b)
        return 0;
    return Ck(b, index);
}
