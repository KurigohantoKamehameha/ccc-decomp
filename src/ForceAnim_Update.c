typedef struct Key { unsigned short flags; char pad2[0x12]; float val; } Key;
typedef struct Anim { float time; signed char flags; unsigned char key; char pad6[2]; char state[0xC]; float val; float angle; } Anim;
extern float g_ParticleStep;
extern float D_08A1F750;
Key *KeyAnim_Advance(Anim *, void *, int, float);
float KeyAnim_GetRatio(Anim *, void *, int);
void ForceAnim_Interpolate(Anim *, void *, void *, int, Key *, float);
int func_089561B4(void *);
int KeyAnim_IsFlag2(Anim *);
float Random_FloatHalf(void);
Key *KeyAnim_GetKey(void *, int, int);
double fabs(double);
double func_089948A0(double, double);
static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}
void ForceAnim_Update(Anim *a, void *t)
{
    Key *k = KeyAnim_Advance(a, t, 0x18, g_ParticleStep);
    float f;
    if (k) {
        f = KeyAnim_GetRatio(a, t, 0x18);
        if (f != 0.0f)
            ForceAnim_Interpolate(a, a->state, t, 0x18, k, f);
        if (!(a->flags & 4))
            a->val = Lerp(k->val, k[1].val, f);
        if (func_089561B4(t) == 2 && KeyAnim_IsFlag2(a))
            a->angle = Random_FloatHalf() * D_08A1F750 * 2.0f;
    }
    if (a->flags & 4) {
        f = a->time - g_ParticleStep;
        if (f != a->time) {
            if (!k)
                k = KeyAnim_GetKey(t, 0x18, a->key);
            if (k[1].flags < 0x4000) {
                float g = KeyAnim_GetRatio(a, t, 0x18);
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
