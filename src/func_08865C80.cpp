struct Group { unsigned int flags[3]; };
struct Unit { void *f0; Unit *foe; char p8[0xC]; int side, f18; char q[0x34]; int f50; char q2[0xEC]; unsigned int f140; char q3[0x38]; int f17C; Group groups[7]; char q4[0xF70]; int f1144; char q5[0x10C]; int f1254; };
struct CmdRow { int v[67]; };
struct Cmds { CmdRow c[2]; int Get(int i, int j) { const Cmds *t = this; return t->c[i].v[j]; } };
struct Units { Unit *u[4]; Unit *At2(int i) { if (i < 0 || i >= 4) return 0; Unit **p = u; p += i; return *p; } Unit *At(int i) { Units *t = this; if (i < 0 || i >= 4) return 0; return t->u[i]; } };
struct Battle { char p[0xF4]; Units u; Cmds cmds; char q[8]; int f324; };
extern "C" {
Battle *Battle_Get(void);
int Chara_GetKind(void *);
int func_0886547C(int, int);
void Flag_Split(unsigned, int *, int *);
int func_08828068(void *);
int func_088280DC(void *);
int func_08828150(void *);
int func_088281C4(void *);
int func_08828238(void *);
int func_08827FF4(void *);
int func_088644DC(Unit *);
int rand(void);
int func_0886E0C4(Unit *, int, int, int, int, int, int, int);
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, int, int, int, int);
}
inline bool HasAt(Group *g, int i, int j) { int word, bit; Flag_Split(j, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
inline bool Has0(Group *g, int j) { int word, bit; Flag_Split(j, &word, &bit); unsigned int *p = &g->flags[word]; int b = bit; return (*p & (1 << b)) != 0; }
inline bool AnyAt(Group *g, int j) { int n = 0; for (int i = 0; i < 7; i++) if (HasAt(g, i, j)) n++; return n > 0; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline bool Bit(Unit *u, unsigned int m) { return (u->f140 & m) != 0; }
inline Unit *At(Units *p, int i) { if (i < 0 || i >= 4) return 0; return p->u[i]; }
inline Unit *AtP(Unit **p, int i) { return i < 0 || i >= 4 ? 0 : p[i]; }
inline float Boost(int n) { return ((float)(n * n) + 100.0f) / 100.0f; }
inline int Resist(Unit *u, int k) { int r = 0; switch (k) { case 1: r = func_08828068(u->f0); break; case 2: r = func_088280DC(u->f0); break; case 3: r = func_08828150(u->f0); break; case 4: r = func_088281C4(u->f0); break; case 5: { int x = func_08828238(u->f0); if (x == 1) r = 0; else r = 255; break; } } return r; }
extern "C" int func_08865C80(Unit *u, int kind, int power, int cmd, int a4, int turns, int a6, int side, bool snd)
{
    if (kind > 0 || kind < 0x3A) {
    Battle *b = Battle_Get();
    if (b && Chara_GetKind(u->f0)) {
    int pct = 0, grp = 0, res = 0, stat = 0;
    Unit *t = AtP(b->u.u, side);
    bool immune = false;
    switch (kind) {
    case 0x34: grp = 1; pct = power; stat = 1; break;
    case 1: if (!(Bit(u, 0x40))) pct = power; else immune = true; grp = 1; stat = 1; break;
    case 2: if (!(Bit(u, 0x40) || (u->f140 & 1))) pct = power; else immune = true; grp = 1; stat = 1; break;
    case 0x2F: if (!(Bit(u, 0x40) || (u->f140 & 1) || Bit(u, 2))) pct = power; else immune = true; grp = 1; stat = 1; break;
    case 3: if (!(Bit(u, 0x40) || (u->f140 & 1) || Bit(u, 2) || Bit(u, 0x20))) pct = power; else immune = true; grp = 1; stat = 1; break;
    case 4: if (!(Bit(u, 0x40) || (u->f140 & 1) || Bit(u, 2) || Bit(u, 0x20) || Bit(u, 4))) pct = power; else immune = true; grp = 1; stat = 1; break;
    case 5: case 6: case 7: case 8:
        if (func_0886547C(cmd, b->cmds.Get(u->side, b->f324))) { pct = power; grp = 2; stat = 1; } else immune = true;
        break;
    case 9:
        if (func_0886547C(cmd, b->cmds.Get(u->side, b->f324))) {
            if (u->f17C > 0) immune = true; else if (u->f17C < turns) { pct = power; grp = 3; } else immune = true;
            stat = 1;
        } else immune = true;
        break;
    case 0xA: pct = power; grp = 5; break;
    case 0xB: case 0xC: case 0xD: case 0xE: case 0xF: case 0x14: case 0x15: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x31: case 0x32: case 0x33: case 0x35: case 0x36: case 0x38: res = 1; break;
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x16:
        if (func_0886547C(cmd, b->cmds.Get(u->side, b->f324))) { pct = power; grp = 4; stat = 1; } else immune = true;
        break;
    }
    if (pct > 0 && !immune && Has0(u->groups, 0x1F)) { res = 0; t->f1254 |= 0x8000; }
    else if (pct > 0 && !immune) {
        int lv = Resist(u, grp);
        if (lv >= 255) { res = 0; t->f1254 |= 0x10000; }
        else if (lv <= 0 || pct >= 255) res = 1;
        else {
            pct = (int)((float)pct * (256.0f - (float)lv) / ((float)func_08827FF4(u->f0) + 256.0f));
            pct = Clamp(pct, 0, 100);
            int rate = pct;
            if (stat) {
                if (u->f50 == 8) rate = (int)((float)pct * 0.5f);
                if (AnyAt(u->groups, 0x16) || AnyAt(u->groups, 0x17)) { float k = (256.0f - (float)func_088644DC(u)) / 256.0f; rate = (int)((float)rate * k); }
            }
            if (t->f18 == 0x12) { float f = (float)rate; float k = Boost(t->f1144); rate = (int)(f * k); };
            Rng g;
            res = rate >= g.next() % 100;
        }
    }
    if (res) {
    int r = func_0886E0C4(u, kind, power, cmd, a4, turns, a6, side);
    if (r && snd) {
        bool play = false;
        switch (kind) {
        case 0x34: break;
        case 1: t->f1254 |= 0x100; play = true; break;
        case 2: t->f1254 |= 8; play = true; break;
        case 0x2F: play = true; break;
        case 3: t->f1254 |= 0x80; play = true; break;
        case 4: t->f1254 |= 0x40; play = true; break;
        case 5: case 6: case 7: case 8: t->f1254 |= 0x200; play = true; break;
        case 9: t->f1254 |= 0x400; play = true; break;
        case 0xA: t->f1254 |= 0x10; break;
        case 0xB: case 0xC: case 0xD: case 0xE: case 0xF: case 0x14: case 0x15: case 0x1C: t->f1254 |= 0x800; break;
        case 0x10: case 0x11: case 0x12: case 0x13: case 0x16: t->f1254 |= 0x20; play = true; break;
        case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1D: case 0x1E: case 0x1F: case 0x21: case 0x22: case 0x31: case 0x32: case 0x33: t->f1254 |= 0x1000; break;
        }
        if (play) { int p = 0; Sound_PlaySeIndex(g_Sound, 0x23, p, 0, 0x7F, 0x40); }
    }
    return r;
    }
    }
    }
    return 0;
}
