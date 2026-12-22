extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" {
struct Unit { int f0; char pad4[0x10]; int f14; int f18; };
struct Side { char pad0[0xF4]; int fF4; char padF8[0x14]; };
struct Battle { char pad0[0x104]; Side side[2]; };
int func_0884BDB4(void); int Flag_Get(int); Battle *Battle_Get(void); int func_08826B4C(int); int Chara_GetMaxHp(int);
float func_0899FE08(const float &, const float &); int func_08815EF0(int, int, int, int, int);
inline Side *Sd(Battle *b, int i) { Side *p = b->side; return &p[i]; }
int func_08849080(Unit *u, int mode)
{
    int k = u->f18;
    int res = -1, id = res; bool sv = k == 0x11 || k == 0x12 || k == 0x13 || k == 0x14;
    int alt = func_0884BDB4();
    if (sv && Flag_Get(0x41)) return res;
    Rng r;
    switch (mode) {
    case 0: if (sv) { int t[3] = { 0, 1, 2 }; int n = 3; id = t[r.next() % n]; } else id = 0; break;
    case 1: id = 3; break;
    case 2: id = 4; break;
    case 3: if (sv) id = alt ? 5 : 6; else id = 5; break;
    case 12: if (sv) id = alt ? 0x27 : 0x28; break;
    case 4: if (sv) { int t[2] = { 7, 8 }; int n = 2; id = t[r.next() % n]; } else id = 7; break;
    case 13: if (sv) id = 9; break;
    case 5: if (sv) { int t[5] = { 0, 1, 2, 10, 11 }; int n = 5; id = t[r.next() % n]; } else { int t[2] = { 10, 0 }; int n = 2; id = t[r.next() % n]; } break;
    case 14: if (sv) id = 0xC; break;
    case 6: if (sv) { int t[3] = { 13, 14, 15 }; int n = 3; id = t[r.next() % n]; } else id = 13; break;
    case 7: {
        bool low = false;
        Battle *b = Battle_Get();
        if (b && u->f14 < 2) {
            if (u->f14 < 2) {
                int hp = Sd(b, u->f14)->fF4;
                int cur = func_08826B4C(u->f0);
                if (cur < hp) {
                    int max = Chara_GetMaxHp(u->f0);
                    float p = func_0899FE08((float)(hp - cur), (float)max);
                    if (sv && p >= 25.0f) low = true; else if (!sv && p >= 5.0f) low = true;
                }
            } else low = false;
        }
        if (low) id = 0x13;
        else if (sv) { int t[3] = { 16, 17, 18 }; int n = 3; id = t[r.next() % n]; }
        else { int t[2] = { 16, 17 }; int n = 2; id = t[r.next() % n]; }
        break;
    }
    }
    if (id != -1) res = func_08815EF0(u->f18, id, 0, 0x7F, 0x40);
    return res;
}
}
