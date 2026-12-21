extern "C" { void Flag_Split(unsigned, int *, int *); }
struct Group { unsigned int flags[3]; };
struct Unit { char p[0x50]; int f50; char q[0x12C]; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35];
    void Clear(int j) { int word, bit; Flag_Split(j, &word, &bit); groups[0].flags[word] &= ~(1 << bit); aD50[0][j] = 0; a97C[0][j] = 0; a5A8[0][j] = 0; a1D4[0][j] = 0; }
    int Value(int j) { int *v = aD50[0]; return v[j]; }
};
struct Battle { char p[0x54]; int flags; char p2[0x9C]; Unit *units[4]; char q[0x2D0]; unsigned char f3D4[2]; int f3D8[2]; char r[0x1C]; unsigned char f3FC[4]; };
static inline bool HasFlag(Group *group, int word, int bit) { return (group->flags[word] & (1u << bit)) != 0; }
static inline bool HasEffect(Unit *u, unsigned flag)
{
    int count = 0;
    int i = 0;
    int word, bit;
    int *wordOut = &word;
    int *bitOut = &bit;
    Group *group = u->groups;
    for (; i < 7; ++i, ++group) {
        Flag_Split(flag, wordOut, bitOut);
        if (HasFlag(group, word, bit)) ++count;
    }
    return count > 0;
}
extern "C" {
extern Battle *g_Battle;
int func_08841D30(Unit *);
void func_08841760(Unit *, int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline unsigned char Locked(Battle *b, int i) { int r = 0; if ((i == 1 && (g_Battle->flags & 0x400)) || b->f3FC[i]) r = 1; return r; }
int func_0884EEFC(Battle *b, int i, unsigned char quick)
{
    bool r = 0;
    int pad[2];
    int *w = pad;
    Unit *u = At(b->units, i);
    int locked = Locked(b, i);
    if (func_08841D30(u) && !locked) {
        if (quick)
            r = 1;
        else if (u->f50 != 6 && HasEffect(u, 0x14)) {
            b->f3D4[i] = 1;
            int n = u->Value(0x14);
            b->f3D8[i] = n < 1 ? 1 : n;
            u->Clear(0x14);
        } else {
            if (u->f50 != 6)
                func_08841760(u, 6);
            r = 1;
        }
    }
    return r;
}
}
