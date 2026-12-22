extern "C" {
struct Fl { int w[3]; };
struct Unit { char pad0[0x180]; Fl f180[7]; };
struct Battle { char pad0[0xF4]; Unit* units[4]; };
void Flag_Split(int, int *, int *); int func_0884B8CC(int);
inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(Unit *u) { int n = 0; const int (*f)[3] = (const int (*)[3])u->f180; for (int i = 0; i < 7; i++) if (Bt(f, i, 0x15)) n++; return n > 0; }
inline int Judge(int *c) {
    int r;
    if (c[0] == 1) { switch (c[1]) { case 1: return 2; case 3: return 1; case 0: case 2: return 0; } return 0; }
    else if (c[0] == 2) { switch (c[1]) { case 0: case 3: return 0; case 1: return 1; case 2: return 2; } return 0; }
    else if (c[0] == 3) { switch (c[1]) { case 3: return 2; case 0: case 1: return 0; case 2: return 1; } return 0; }
    else { r = -1; if (c[0] == 0) { r = c[1] == 0 ? -1 : 1; } }
    return r;
}
int func_08851C5C(Battle *b, int *c)
{
    Unit **us = b->units;
    if (Any(us[0]))
        return 0;
    if (Any(us[1]))
        return 1;
    if (func_0884B8CC(c[0]) && func_0884B8CC(c[1]))
        return -1;
    if (func_0884B8CC(c[0])) {
        if (c[1] == 0)
            return -1;
        return 1;
    }
    if (func_0884B8CC(c[1])) {
        if (c[0] == 0)
            return -1;
        return 0;
    }
    return Judge(c);
}
}
