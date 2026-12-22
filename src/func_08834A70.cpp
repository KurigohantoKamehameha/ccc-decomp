extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" {
struct Res { int v[25]; };
struct Unit { int f0; char pad4[0x1380]; int f1384; };
struct Side { char pad0[0x4C]; int f4C; char pad50[0x4]; Res res; char padB8[0x40]; int fF8; int fFC; char pad100[0x8]; int f108; };
struct Battle { char pad0[0xF4]; Unit* units[4]; Side side[2]; };
Res func_08861D18(Unit *, Side *, int *, int *, int *, int *);
int func_0884BA5C(void);
void func_088344F8(Battle *, int);
int func_0882970C(int, int, int);
void func_08835554(Battle *, int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int Pick(Unit *t) {
    int a[4] = { -1, -1, -1, -1 };
    for (int i = 0; i < 4; i++) a[i] = -1;
    int n = 0;
    for (int k = 0; k < 4; k++) { int m = func_0882970C(t->f0, k, 2); if (m != -1) a[n++] = m; }
    int r = -1;
    if (n > 0) { Rng g; r = a[g.next() % n]; }
    return r;
}
void func_08834A70(Battle *b, int idx)
{
    int cmd = 0, v1 = -1, rate = 0, v3 = -1;
    Unit **us;
    b->side[idx].res = func_08861D18(At(us = b->units, idx), &b->side[idx], &cmd, &v1, &rate, &v3);
    b->side[idx].f4C = 6;
    Unit *u = At(us, idx);
    if (u)
        u->f1384 = v3;
    if (!func_0884BA5C())
        func_088344F8(b, idx);
    Unit *t = idx == 0 ? us[2] : us[3];
    if (cmd && t) {
        int slot = -1;
        bool hit;
        if (rate <= 0)
            hit = false;
        else if (rate >= 100)
            hit = true;
        else {
            Rng r;
            hit = rate >= r.next() % 100 + 1;
        }
        if (hit) {
            if (cmd == 5) {
                int a[4] = { -1, -1, -1, -1 };
                for (int i = 0; i < 4; i++)
                    a[i] = -1;
                int n = 0;
                for (int k = 0; k < 4; k++) {
                    int m = func_0882970C(t->f0, k, 2);
                    if (m != -1)
                        a[n++] = m;
                }
                if (n > 0) {
                    Rng g;
                    slot = a[g.next() % n];
                }
            } else
                slot = func_0882970C(t->f0, cmd - 1, 2);
        }
        if (slot != -1) {
            b->side[idx].fFC = 1;
            b->side[idx].f108 = slot;
            b->side[idx].fF8 = v1;
        }
    }
    func_08835554(b, idx);
}
}
