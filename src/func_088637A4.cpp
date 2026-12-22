extern "C" void Flag_Split(unsigned, int *, int *);
struct Group { unsigned int flags[3]; };
struct Unit { char p[0x180]; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35];
    int Turn(int g, int j) { int *v = aD50[0]; return v[g * 35 + j]; }
    int Val(int g, int j) { int *v = a1D4[0]; return v[g * 35 + j]; } };
inline bool Has(Group *g, int i, int id) { int word, bit; Flag_Split(id, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
extern "C" int func_088637A4(Unit *u, int *turns, int *vals, int mode, int id)
{
    int n = 0;
    for (int i = 0; i < 2; i++) {
        vals[i] = 0;
        turns[i] = 0;
    }
    if (Has(u->groups, 0, id)) {
        turns[0] = u->Turn(0, id);
        vals[0] = u->Val(0, id);
        n = 1;
    }
    if ((mode == 1 || mode == -1) && Has(u->groups, 2, id)) {
        turns[n] = u->Turn(2, id);
        vals[n] = u->Val(2, id);
        n++;
    }
    if ((mode == 2 || mode == -1) && Has(u->groups, 1, id)) {
        turns[n] = u->Turn(1, id);
        vals[n] = u->Val(1, id);
        n++;
    }
    if ((mode == 3 || mode == -1) && Has(u->groups, 3, id)) {
        turns[n] = u->Turn(3, id);
        vals[n] = u->Val(3, id);
        n++;
    }
    return n;
}
