struct Cam { char p[0x3D8]; int f3D8; };
struct Pad { char p[0x5C]; int f5C; bool Off() const { return f5C == 0; } };
extern "C" { extern Pad g_Pad; extern Cam *D_08A27468; extern void *g_Sound; int func_08805724(void); int Flag_Get(int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); float func_089078A0(void *); double fabs(double); extern const double D_089AF428; }
struct V2 { float x, y; float Sq() const { return x * x + y * y; } } __attribute__((aligned(16)));
struct Actor { char p00[0xC]; int kind; char p10[0xC]; int f1C; char p20[0xC]; int state; char p30[0x10]; int f40; char p44[0x1FC]; int pad; char p244[0x10]; float sx, sy; char p25C[0x214]; void *motion; char p474[0x88]; float frame;
    float Left() const { if (!motion) return 0.0f; if (!(frame < func_089078A0(motion))) return 0.0f; return func_089078A0(motion) - frame; }
    bool Moving() const { return (pad & 0xF) || sx != 0.0f || sy != 0.0f; } };
extern "C" float func_08822E94(Actor *, int *);
inline void PlaySe(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int Step(Actor *a) { V2 d; d.x = a->sx; d.y = a->sy; int r = 1; if ((a->pad & 0xF) || !(d.x * d.x + d.y * d.y < 0.9f * 0.9f)) r = 2; return r; }
extern "C" int func_0881B30C(Actor *a)
{
    int r = -1;
    if (!(a->f40 & 1))
        return -1;
    if (a->f40 & 6)
        return -1;
    if (a->f1C & 0x80)
        return 0x11;
    if (func_08805724())
        return 0;
    if (a->kind == 0) {
        if (g_Pad.Off()) {
            if (!Flag_Get(0x60) && !Flag_Get(0x62) && !Flag_Get(0x7E) && !Flag_Get(0x45)) {
                a->f40 |= 2;
                r = 0x18;
                if (a->state != 0x18)
                    PlaySe(0x33, false);
            }
        } else if (a->state == 0x18) {
            bool done = false;
            if (a->Left() <= 22.0f)
                done = true;
            if ((a->pad & 0xF) || a->sx != 0.0f || a->sy != 0.0f) {
                if (fabs(func_08822E94(a, 0) * 57.29578f) > D_089AF428 && !(a->f40 & 0x2000) && D_08A27468->f3D8 >= 4) {
                    a->f40 |= 2;
                    a->f40 &= ~1;
                }
                if (done)
                    r = Step(a);
            }
        } else if ((a->pad & 0xF) || a->sx != 0.0f || a->sy != 0.0f) {
            if (fabs(func_08822E94(a, 0) * 57.29578f) > D_089AF428 && !(a->f40 & 0x2000)) {
                if (D_08A27468->f3D8 >= 4) {
                    r = 3;
                    a->f40 |= 2;
                    a->f40 &= ~1;
                }
            } else
                r = Step(a);
        } else
            r = 0;
    } else if ((a->pad & 0xF) || a->sx != 0.0f || a->sy != 0.0f) {
        if (fabs(func_08822E94(a, 0) * 57.29578f) > D_089AF428 && !(a->f40 & 0x2000)) {
            if (D_08A27468->f3D8 >= 4) {
                r = 3;
                a->f40 |= 2;
                a->f40 &= ~1;
            }
        } else
            r = Step(a);
    } else
        r = 0;
    return r;
}
