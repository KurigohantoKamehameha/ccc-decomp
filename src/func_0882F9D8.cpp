struct Vec { float x, y, z; int w; };
struct Cfg { int f0, idx, f8; float fC, f10, f14, f18, f1C, f20, f24; int rest[11]; };
struct Turn { char p[0x14]; int kind; };
struct Battle { char p[0x370]; Turn *turn; };
struct Cam { char p[0x400]; Vec f400; };
extern "C" {
Battle *Battle_Get(void);
void func_0882F6FC(Cam *, int, Vec *, float, float, float);
void func_0882D65C(Cam *, int, Vec *, Vec *, float, float, float, float);
}
inline float MaxR(const float &v, const float &lo) { return v < lo ? lo : v; }
inline float Mirror(int k, float v) { float r = v; if (k == 1 || k == 3) r = -v; return r; }
inline float Flip(int k, float v) { if (k == 1 || k == 3) return -v; return v; }
extern "C" bool func_0882F9D8(Cam *s, int a, Vec *v, Cfg c)
{
    Battle *b = Battle_Get();
    if (b == 0)
        return false;
    func_0882F6FC(s, c.idx, v, 0.0f, 0.0f, 0.0f);
    v->y = MaxR(v->y, 0.0f);
    int kind = b->turn->kind;
    float z = c.f14, x = c.fC, y = Mirror(kind, c.f10), w = c.f18;
    func_0882D65C(s, a, v, &s->f400, z, x, y, w);
    if (c.f1C != 0.0f || c.f20 != 0.0f || c.f24 != 0.0f)
        func_0882F6FC(s, c.idx, v, Flip(kind, c.f1C), c.f20, c.f24);
    return true;
}
