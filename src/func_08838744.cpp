struct V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct Hit { int f0, f4, f8, fC, f10, f14, f18; V v; unsigned char b30, b31; Hit() { f18 = -1; f14 = -1; f10 = -1; fC = -1; f0 = -1; f4 = 0; v = V(0.0f, 0.0f, 0.0f); b30 = 1; b31 = 0; f8 = 100;  } };
extern "C" {
struct Hud;
struct Unit { int f0; char pad4[0x10]; int f14; int f18; char pad1C[0x34]; int f50; char pad54[0xC]; };
struct Battle { char pad0[0xF4]; Unit* units[4]; char pad104[0x228]; int f32C; char pad330[0x48]; int f378; char pad37C[0x58]; unsigned char f3D4[4]; int f3D8[2]; Hud* f3E0; char pad3E4[0x1C]; };
extern Battle *g_Battle;
extern void *g_Sound;
int func_08912D28(void *, int);
int func_088423E0(Unit *);
int Chara_GetMaxHp(int);
void func_08857678(Hud *, int, int, int, int, int, int, int);
void func_08826D0C(int, int);
void func_08841760(Unit *, int);
void func_08842A90(Unit *, Hit);
int func_08838020(Battle *);
void func_0883B434(Battle *);
void func_08837CE0(Battle *);
int func_08838AF4(Battle *);
void func_08838AFC(Battle *);
int func_08838304(Battle *);
void func_08838358(Battle *);
int func_0883B864(Battle *);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int func_08838744(Battle *b)
{
    int res = 0;
    int n = 0;
    if (b->f3D4[0] && b->f3D4[1]) {
        if (!func_08912D28(g_Sound, 1))
            n = 4;
    } else {
        for (int i = 0; i < 4; i++) {
            bool has = At(b->units, i) != 0;
            if (has) {
                Unit *u = At(b->units, i);
                if (u->f50 == 6 && b->f3D4[i]) {
                    if (func_088423E0(u)) {
                        func_08841760(u, 7);
                        int dmg = (int)((float)(Chara_GetMaxHp(u->f0) * b->f3D8[i]) / 100.0f);
                        func_08857678(g_Battle->f3E0, u->f14, dmg, -1, 12, 0, 0, 0);
                        func_08826D0C(u->f0, dmg);
                        Hit hit;
                        int act = 0;
                        if (u->f18 == 0x16)
                            act = 4;
                        hit.fC = act;
                        hit.f10 = 0x103401E;
                        func_08842A90(u, hit);
                    }
                } else if (u->f50 != 7)
                    n++;
            } else
                n++;
        }
    }
    if (n >= 4) {
        b->f32C &= ~0x20;
        b->f3D4[1] = 0;
        b->f3D4[0] = 0;
        if (func_08838020(b)) {
            b->f32C |= 8;
            func_0883B434(b);
        } else if (b->f378 != -1)
            func_08837CE0(b);
        else if (func_08838AF4(b)) {
            b->f32C |= 0x40;
            func_08838AFC(b);
        } else if (func_08838304(b)) {
            b->f32C |= 0x10;
            func_08838358(b);
        } else if (b->f32C & 0x100) {
            b->f32C &= ~0x100;
            b->f32C |= 1;
        } else
            res = func_0883B864(b);
    }
    return res;
}
}
