struct A;
struct D { int f0, power; bool crit; int damage, f10, type; float f18, f1C, f20; unsigned char canCrit; char p25[3]; float f28; int f2C, f30; };
extern "C" {
int rand(void);
int func_08827E24(A *);
int func_08829600(A *);
int func_08827E98(A *);
int func_08827FF4(A *);
int func_08827F0C(A *);
int func_08825CC4(int, int, int);
}
struct Rng { unsigned int s, f4; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline int AtLeast(int a, const int &b) { return a < b ? b : a; }
inline int Roll() { Rng g; return g.next() % 100 + 1; }
inline float Def(A *b) { float def = func_08827E98(b); return 512.0f - def; }
inline void Floor(float &a, const float &b) { float r = a; if (!(b <= a)) r = b; a = r; }
inline int Range(const int &a, int b, int c) { return func_08825CC4(a, b, c); }
extern "C" int func_08828F88(A *a, A *b, D *d)
{
    float zero = 0.0f;
    float atk = func_08827E24(a);
    if (!(atk < 128.0f))
        atk = (atk - 128.0f) * 0.25f + 128.0f;
    float lv = func_08829600(a) + atk;
    atk = lv * func_08829600(a) * 0.125f + atk;
    float def = Def(b) * 0.001953125f;
    float total = atk * def;
    float rate = d->f28;
    if (rate == -1.0f)
        rate = d->power / 100.0f;
    else
        rate = d->f28;
    float guard = (d->f18 + 16.0f) * 0.0625f * (16.0f - d->f1C) * 0.0625f * (0x100 - d->f2C) * 0.00390625f;
    Floor(guard, 0.0f);
    float crit = 1.0f;
    if (d->canCrit && !d->type) {
        float k = (func_08827FF4(a) - func_08827F0C(b) + 100) * 25.0f;
        int c = Clamp((int)(k / (0x200 - func_08827FF4(a)) + d->f20) + d->f30, 0, 100);
        if (c > 0) {
            if (Roll() <= c) {
                d->crit = true;
                crit = 1.5f;
            }
        }
    }
    float luck = (func_08827F0C(a) - func_08827F0C(b)) * 0.5f;
    int bot, top;
    if (!(luck <= zero)) {
        top = (int)(luck + 271.0f);
        bot = 0xF0;
    } else {
        top = 0x10F;
        bot = (int)(luck + 240.0f);
    }
    int low = 0;
    int r = Range(low, bot, top);
    int dmg = AtLeast((int)(rate * total * guard * crit * r * 0.00390625f), 0);
    int v = dmg;
    if (d->type == 1)
        v = (int)(dmg / 10.0f);
    else if (d->type == 2)
        v = (int)(dmg * 0.5f);
    d->damage = v;
    int hit = v > 0;
    if (d->type)
        hit = 0;
    return hit;
}
