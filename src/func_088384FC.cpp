extern "C" {
struct Unit { int actor; char p[0x10]; int f14; };
struct Hud;
struct Battle { char p[0xF4]; Unit *units[4]; char q[0x2D0]; unsigned char f3D4[2]; int f3D8[2]; Hud *hud; };
extern Battle *g_Battle;
int Chara_GetMaxHp(int);
void func_08857678(Hud *, int, int, int, int, int, int, int);
void func_08826D0C(int, int);
void func_08849554(Unit *, int, int);
void func_08841760(Unit *, int);
}
struct V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct Hit { int f0, f4, f8, fC, f10, f14, f18; V v; unsigned char b30, b31; Hit() { f18 = -1; f14 = -1; f0 = -1; f4 = 0; v = V(0.0f, 0.0f, 0.0f); b30 = 1; b31 = 0; f8 = 100; fC = 0; f10 = 0x103401E; } };
extern "C" void func_08842A90(Unit *, Hit);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
extern "C" void func_088384FC(Battle *b)
{
    Unit **units = b->units;
    if (b->f3D4[0] && b->f3D4[1]) {
        for (int i = 0; i < 2; i++) {
            Unit *u = At(units, i);
            int dmg = (int)((float)(Chara_GetMaxHp(u->actor) * b->f3D8[i]) / 100.0f);
            func_08857678(g_Battle->hud, u->f14, dmg, -1, 12, 0, 0, 0);
            func_08826D0C(u->actor, dmg);
            Hit hit;
            func_08842A90(u, hit);
            if (i == 0)
                func_08849554(u, 0x15, 0);
        }
    } else {
        for (int i = 0; i < 2; i++)
            if (b->f3D4[i])
                func_08841760(At(units, i), 6);
    }
}
