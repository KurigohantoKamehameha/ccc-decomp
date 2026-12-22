extern "C" { void Flag_Split(unsigned, int *, int *); }
struct Group { unsigned int flags[3]; };
struct Chara;
struct Unit { Chara *f0; Unit *f4; char p8[0xC]; int side; int f18; char p1C[0x164]; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35]; char p1124[0x20]; int f1144; char p1148[0x21C]; bool f1364; int f1368, f136C, f1370;
    bool Any() const { for (int i = 0; i < 7; i++) for (int j = 0; j < 3; j++) if (groups[i].flags[j]) return true; return false; }
    void Clear(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); groups[i].flags[word] &= ~(1 << bit); aD50[i][j] = 0; a97C[i][j] = 0; a5A8[i][j] = 0; a1D4[i][j] = 0; }
};
inline bool HasAt(Group *g, int i, int j) { int word, bit; Flag_Split(j, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" const int D_089B2858[21];
inline bool AnyAt(Group *g, int j) { int n = 0; for (int i = 0; i < 7; i++) if (HasAt(g, i, j)) n++; return n > 0; }
extern "C" bool func_0886C63C(Unit *u, int mode)
{
    bool r = false;
    if (mode == 1) {
        int ids[21];
        int n = 0;
        for (unsigned int k = 0; k < 21; k++)
            if (AnyAt(u->groups, D_089B2858[k]))
                ids[n++] = D_089B2858[k];
        if (n > 0) {
            Rng g;
            int x = g.next() % n;
            for (int i = 0; i < 7; i++) {
                if (HasAt(u->groups, i, ids[x]))
                    r = true;
                u->Clear(i, ids[x]);
            }
        }
    } else if (mode == 2) {
        for (unsigned int k = 0; k < 21; k++)
            for (int i = 0; i < 7; i++) {
                if (HasAt(u->groups, i, D_089B2858[k]))
                    r = true;
                u->Clear(i, D_089B2858[k]);
            }
    }
    return r;
}
