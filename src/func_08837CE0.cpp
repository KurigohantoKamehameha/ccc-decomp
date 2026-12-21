extern "C" {
struct Unit { int f0, f4; char p[0x1244]; int f124C, f1250, f1254; };
struct Side { char p[0xD0]; int fD0, fD4, fD8; char q[0x30]; };
struct Slot { int a, b, c, d, e; };
struct Hud { char p[0x88C]; int f88C, f890, f894; Slot slots[2]; void Set(int i, int v) { slots[i].a = v; slots[i].b = -1; slots[i].c = 0; slots[i].d = 2; } };
struct Battle { char p[0xF4]; Unit *units[4]; Side side[2]; char q[0x10]; unsigned int f32C; char r[0x48]; int cur; char t[0x64]; Hud *hud; };
extern void *g_Sound;
int func_0884F3B0(Battle *, int, int, bool, bool, int);
void func_0884F5B0(Battle *, int, int, int);
void func_08857634(Hud *);
void Sound_PlaySeIndex(void *, int, int, int, int, int);
void func_088373F8(int, int, Unit *, int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
void func_08837CE0(Battle *b)
{
    Unit *unit = At(b->units, b->cur);
    unit->f124C = 0;
    unit->f1250 = 0;
    unit->f1254 = 0;
    int f4 = unit->f4;
    int n = ++b->side[b->cur].fD8;
    if (n == 1) {
        b->f32C |= 4;
        if (func_0884F3B0(b, b->cur, 0x12, 1, 1, 0))
            func_0884F5B0(b, b->cur, 0, 0);
    } else if (n == 2) {
        b->f32C |= 0x80;
        if (func_0884F3B0(b, b->cur, 0x13, 1, 1, 0))
            func_0884F5B0(b, b->cur, 0, 0);
    }
    func_08857634(b->hud);
    int z = 0;
    Sound_PlaySeIndex(g_Sound, 0x22, z, 0, 0x7F, 0x40);
    Hud *h = b->hud;
    h->f88C = 7;
    h->f890 = 0;
    h->f894 = 0;
    if (b->cur == 0) {
        b->hud->Set(b->cur, (b->side[b->cur].fD0 - 1) % 6 + 1);
    }
    func_088373F8(n, b->cur, unit, f4);
}
}
