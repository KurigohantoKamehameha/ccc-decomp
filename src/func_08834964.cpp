struct Unit { char p[0x18]; int f18, f1C; char q[0x1190]; int f11B0; };
struct Battle { char p[0xF4]; Unit *units[4]; };
extern "C" { int func_088071B8(void); int func_08833B20(int, int, int, int, int); }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" int func_08834964(Battle *b, int i, int k, int p3)
{
    Unit *u = b->units[i];
    int id = u->f11B0;
    int n;
    if (id != -1) {
        n = id;
        if (!p3 && !func_088071B8() && id > 0 && id < 9)
            n = id + 1;
        n = Clamp(n, 0, 9);
    } else if (u) {
        int a = u->f1C, c = u->f18;
        int o = -1;
        if (i == 0) {
            Unit *v = b->units[2];
            if (v)
                o = v->f18;
        } else if (i == 1) {
            Unit *v = b->units[3];
            if (v)
                o = v->f18;
        }
        n = func_08833B20(a, c, o, k, p3);
    } else
        n = 6;
    return n;
}
