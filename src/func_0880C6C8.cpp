struct Pos { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat { Pos r[4]; };
struct Actor { char p00[0x14]; int f14; char p18[0x14]; int f2C; char p30[0x10]; int f40; char p44[0x3AC]; char f3F0[0x80]; void *motion; char p474[0x88]; float frame; char p500[0x3DC]; int *f8DC; char p8E0[0x1B0]; float fA90; char pA94[0x113C]; int f1BD0;
    float Left() const { if (!motion) return 0.0f; if (!(frame < func(motion))) return 0.0f; return func(motion) - frame; } static float func(void *); };
extern "C" {
void func_0880BC98(Actor *, int); int BgField_Get(void); int func_089601D4(int); void Actor_GetPos(Actor *, Pos *); int Flag_Get(int); float func_089078A0(void *);
void func_088FCF98(void *, int, Mat *); void func_0880CB60(Actor *, int, int); void func_0880A74C(Actor *, int);
}
inline float Actor::func(void *m) { return func_089078A0(m); }
extern "C" void func_0880C6C8(Actor *a, int arg)
{
    int argValue = arg;
    Pos spos;
    Mat m;
    int step = 0;
    func_0880BC98(a, argValue);
    if (0x10000 & a->f40)
        return;
    float lim, h;
    float value;
    int field = BgField_Get();
    if (field && func_089601D4(field))
        return;
    Actor_GetPos(a, &spos);
    if (Flag_Get(0x60)) {
        if (a->f8DC && (a->f2C == 1 || a->f2C == 2) && (*a->f8DC & 2))
            step = 1;
    } else {
        if (a->f14 == 0x9B) {
            if (a->f8DC && a->f1BD0 == 3 && a->Left() == 0.0f)
                step = 1;
        } else if (a->f14 == 0x23) {
            if (a->f8DC && a->f1BD0 == 0x13A && a->Left() == 0.0f)
                step = 1;
        }
        if (!step) {
            func_088FCF98(a->f3F0, 0x10, &m);
            int x400000 = a->f40 & 0x400000;
            h = __builtin_allegrex_abs_s(spos.y - (3 + m.r)->y + a->fA90);
            if (!(x400000)) {
                lim = 0.05f;
                float next = h;
                if (Flag_Get(0x62))
                    lim = 0.025f;
                else if (Flag_Get(0x7E))
                    lim = (a->f14 == 0) ? 0.003f : 0.0125f;
                if (next > lim)
                    a->f40 |= 0x400000;
            } else {
                float temp = h;
                lim = 0.025f;
                if (Flag_Get(0x62))
                    lim = 0.0125f;
                else if (Flag_Get(0x7E))
                    lim = (a->f14 == 0) ? 0.003f : 0.005f;
                if (lim > temp) {
                    a->f40 &= ~0x400000;
                    step = 1;
                }
            }
            func_088FCF98(a->f3F0, 0x13, &m);
            h = __builtin_allegrex_abs_s(spos.y - m.r[3].y + a->fA90);
            if (!(0x800000 & a->f40)) {
                lim = 0.05f;
                if (Flag_Get(0x62))
                    lim = 0.025f;
                else if (Flag_Get(0x7E))
                    lim = ((!(a->f14)) ? 0.006f : 0.0125f);
                value = h;
                if (value > lim)
                    a->f40 |= 0x800000;
            } else {
                lim = 0.025f;
                if (Flag_Get(0x62))
                    lim = 0.0125f;
                else if (Flag_Get(0x7E))
                    lim = (a->f14 == 0) ? 0.003f : 0.005f;
                float local = h;
                if (lim > local) {
                    a->f40 &= ~0x800000;
                    step = 1;
                }
            }
        }
        func_0880CB60(a, argValue, step);
    }
    func_0880A74C(a, step);
}
