extern "C" {
int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
struct Hud { char pad0[0x7EC]; unsigned int f7EC; char pad7F0[0x10]; };
struct Side { int cmd[6]; char pad18[0x18]; unsigned char f30[6]; char pad36[0x12]; int f48; char pad4C[0x4]; int f50; char pad54[0x64]; int fB8; char padBC[0x50]; };
struct Battle { char pad0[0x104]; Side side[2]; char pad31C[0xC4]; Hud* f3E0; char pad3E4[0x1C]; };
struct Pad { char p0[0x44]; int f44; char p48[0xC]; int f54; char p58[0xC]; int f64; };
extern Pad g_Pad;
extern Battle *g_Battle;
extern void *g_Sound;
extern int D_08A28450[1];
int func_088504DC(Battle *);
int func_088504F0(Battle *);
int func_0884B8B4(int);
int func_0884B8A8(int);
int func_0884B8C0(int);
int func_0884B8F4(int);
int func_0884B8E0(int);
void func_088504D0(Battle *, void *);
void func_088504E4(Battle *, int);
void func_088336E8(int *, Hud *);
void func_08856E4C(Hud *, int);
void func_0890E89C(Pad *);
int func_088343BC(Battle *, int, int);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline void AddMp(Battle *b, int i, int d) { b->side[i].f50 += d; }
inline bool Trig(int v) { return v == 0; }
int func_08836730(Battle *b, int side, int *act, int idx)
{
    int r = 0;
    int used = 0;
    int back = 0;
    if (func_088504DC(b)) {
        if (func_088504F0(b)) {
            int o = side == 0;
            int pick = 0;
            if (!b->side[o].f30[idx]) {
                int c = b->side[o].cmd[idx];
                if (func_0884B8B4(c)) { used = 1; *act = 1; }
                else if (func_0884B8A8(c)) { used = 1; *act = 3; }
                else if (func_0884B8C0(c)) { used = 1; *act = 2; }
                else if (func_0884B8F4(c)) { used = 1; *act = 2; }
                else pick = 1;
            } else { pick = 1; used = pick; }
            if (pick) { Rng g; unsigned short k = g.next() % 3u; *act = D_08A28450[k]; }
            if (idx == 5) func_088504D0(b, 0);
            r = 1;
        }
    } else {
        func_088336E8(&b->side[side].f48, b->f3E0);
        if (Trig(g_Pad.f44)) {
            func_088504D0(b, (void *)1);
            func_088504E4(b, 2);
            back = 1;
        } else if (Trig(g_Pad.f54)) {
            switch (b->side[side].f48) {
            case 1: r = used = 1; *act = 1; break;
            case 3: r = used = 1; *act = 3; break;
            case 2: r = used = 1; *act = 2; break;
            default: if (*act) r = 1; break;
            }
        } else if (Trig(g_Pad.f64)) {
            { int v = (b->f3E0->f7EC & 1) ^ 1; func_08856E4C(b->f3E0, v != 0); }
            b->side[side].f48 = 0;
            func_0890E89C(&g_Pad);
            Play(0, true);
        }
    }
    if (r) Play(3, true);
    else if (back) Play(3, true);
    if (used) {
        int v = func_088343BC(b, side, idx);
        AddMp(g_Battle, side, -v);
        if (func_0884B8E0(b->side[side].cmd[idx])) {
            if (b->side[0].fB8 > 0) b->side[0].fB8--;
        }
    }
    return r;
}
}
