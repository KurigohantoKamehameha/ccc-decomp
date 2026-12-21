extern "C" { void Flag_Split(unsigned, int *, int *); }
struct Group { unsigned int flags[3]; };
struct Unit { char p[0x180]; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35];
    void Clear(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); groups[i].flags[word] &= ~(1 << bit); aD50[i][j] = 0; a97C[i][j] = 0; a5A8[i][j] = 0; a1D4[i][j] = 0; }
};
inline bool HasAt(Group *g, int i, int j) { int word, bit; Flag_Split(j, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
inline int Get(int (*t)[35], int i, int j) { return t[i][j]; }
extern "C" {
extern const int D_089B2858[21], D_089B28AC[21];
void func_0886E0C4(void *, int, int, int, int, int, int, int);
bool func_0886C9A4(Unit *u, void *arg)
{
    bool r = false;
    for (unsigned int k = 0; k < 21; k++) {
        for (int i = 0; i < 7; i++) {
            if (HasAt(u->groups, i, D_089B2858[k])) {
                r = true;
                func_0886E0C4(arg, D_089B28AC[k], Get(u->a1D4, i, D_089B2858[k]), i, Get(u->a5A8, i, D_089B2858[k]), Get(u->a97C, i, D_089B2858[k]), Get(u->aD50, i, D_089B2858[k]), 0);
                u->Clear(i, D_089B2858[k]);
            }
        }
    }
    return r;
}
}
