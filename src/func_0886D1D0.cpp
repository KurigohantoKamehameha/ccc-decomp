extern "C" { void Flag_Split(unsigned, int *, int *); }
struct Group { unsigned int flags[3]; };
struct Chara;
struct Unit { Chara *f0; Unit *f4; char p8[0xC]; int side; int f18; char p1C[0x164]; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35]; char p1124[0x20]; int f1144; char p1148[0x21C]; bool f1364; int f1368, f136C, f1370;
    int Shown(int sd) const { int r = 1; if (sd && side != 0 && side != 2) r = 0; return r; }
    void Clear(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); groups[i].flags[word] &= ~(1 << bit); aD50[i][j] = 0; a97C[i][j] = 0; a5A8[i][j] = 0; a1D4[i][j] = 0; }
};
inline bool Any(Unit *u) { for (int i = 0; i < 7; i++) for (int j = 0; j < 3; j++) if (u->groups[i].flags[j]) return true; return false; }
struct Battle { char p[0x320]; int f320; char q[0xFC]; bool f420; int f424; };
struct Snd { int f0; char q[0x20]; int f24; };
extern "C" {
extern Snd *g_Sound;
Battle *Battle_Get(void);
bool func_0886C54C(int, bool);
int Chara_GetMaxHp(Chara *);
int Chara_GetHp(Chara *);
void func_08826DDC(Chara *, int);
void func_088272C4(Chara *, int);
void Sound_StopVoice(Snd *, int, int);
}
struct Chan { char p[0x20]; int f20; };
inline void FadeBgm(Battle *b, int n) { Snd *snd = g_Sound; Chan *c = (Chan *)((char *)snd + 4); if (c->f20 != b->f320) { Sound_StopVoice(snd, 0, n); b->f420 = true; b->f424 = n; } }
inline bool HasAt(Group *g, int i, int j) { int word, bit; Flag_Split(j, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
extern "C" void func_0886D1D0(Unit *u, bool side)
{
    if (Any(u)) {
        for (int i = 0; i < 7; i++) {
            for (int j = 0; j < 35; j++) {
                if (HasAt(u->groups, i, j)) {
                    bool act = func_0886C54C(u->a5A8[i][j], side);
                    int ended = 0;
                    if (act) {
                        if (j == 0x13) {
                            int v = Chara_GetMaxHp(u->f0) * u->aD50[i][j] / 100;
                            if (v > 0) {
                                func_08826DDC(u->f0, v);
                                if (u->Shown(side)) { { int one = 1; u->f1364 = one; } u->f136C += v; }
                            }
                        } else if (j == 0x1E) {
                            int v = Chara_GetHp(u->f0) * u->aD50[i][j] / 100;
                            if (v > 0) {
                                func_088272C4(u->f0, v);
                                if (u->Shown(side)) { { int one = 1; u->f1364 = one; } u->f1370 += v; }
                            }
                        }
                        if (u->a5A8[i][j] != 3) { if (--u->a97C[i][j] < 0) ended = 1; }
                    }
                    if (ended) {
                        if (j == 0x1B) {
Battle *b = Battle_Get();
 if (b) FadeBgm(b, 15);
 }
                        u->Clear(i, j);
                    }
                }
            }
        }
    }
}
