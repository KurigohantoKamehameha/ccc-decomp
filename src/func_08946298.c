typedef struct Key { unsigned short flags; char pad2[0x12]; float val; } Key;
typedef struct Anim { float time; signed char flags; unsigned char key; char pad6[2]; char state[0xC]; float val; float angle; } Anim;
extern float D_08AEFED4;
extern float D_08A1F750;
Key *func_08944534(Anim *, void *, int, float);
float func_08944270(Anim *, void *, int);
void func_089461DC(Anim *, void *, void *, int, Key *, float);
int func_089561B4(void *);
int func_08944850(Anim *);
float func_08946CBC(void);
Key *func_089441FC(void *, int, int);
double fabs(double);
double func_089948A0(double, double);
static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}
void func_08946298(Anim *a, void *t)
{
    Key *k = func_08944534(a, t, 0x18, D_08AEFED4);
    float f;
    if (k) {
        f = func_08944270(a, t, 0x18);
        if (f != 0.0f)
            func_089461DC(a, a->state, t, 0x18, k, f);
        if (!(a->flags & 4))
            a->val = Lerp(k->val, k[1].val, f);
        if (func_089561B4(t) == 2 && func_08944850(a))
            a->angle = func_08946CBC() * D_08A1F750 * 2.0f;
    }
    if (a->flags & 4) {
        f = a->time - D_08AEFED4;
        if (f != a->time) {
            if (!k)
                k = func_089441FC(t, 0x18, a->key);
            if (k[1].flags < 0x4000) {
                float g = func_08944270(a, t, 0x18);
                float v = Lerp(k->val, k[1].val, g);
                a->val = func_089948A0(a->val, v * fabs(a->time - f));
                if (!(a->val <= k[1].val))
                    a->val = k[1].val;
            } else {
                a->val = func_089948A0(a->val, k->val * fabs(a->time - f));
            }
        }
    }
}
