#include "game/value_anims.h"

extern "C" {
extern float g_ParticleStep;
extern float D_08A1F750;
ForceKey *KeyAnim_Advance(ForceKeyAnim *, void *, int, float);
float KeyAnim_GetRatio(ForceKeyAnim *, void *, int);
void ForceAnim_Interpolate(ForceKeyAnim *, void *, void *, int, ForceKey *, float);
int ForceKeys_GetKind(void *);
int KeyAnim_IsFlag2(ForceKeyAnim *);
float Random_FloatHalf(void);
ForceKey *KeyAnim_GetKey(void *, int, int);
double fabs(double);
double func_089948A0(double, double);

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

void ForceAnim_Update(ForceKeyAnim *forceKeyAnim, char *t)
{
    ForceKey *k = KeyAnim_Advance(forceKeyAnim, t, 0x18, g_ParticleStep);
    float f;
    if (k) {
        f = KeyAnim_GetRatio(forceKeyAnim, t, 0x18);
        if (f != 0.0f)
            ForceAnim_Interpolate(forceKeyAnim, ((char *)&forceKeyAnim->force), t, 0x18, k, f);
        if (!(forceKeyAnim->flags & 4))
            forceKeyAnim->strength = Lerp(k->strength, k[1].strength, f);
        if (ForceKeys_GetKind(t) == 2 && KeyAnim_IsFlag2(forceKeyAnim))
            forceKeyAnim->angle = Random_FloatHalf() * D_08A1F750 * 2.0f;
    }
    if (forceKeyAnim->flags & 4) {
        f = forceKeyAnim->time - g_ParticleStep;
        if (f != forceKeyAnim->time) {
            if (!k)
                k = KeyAnim_GetKey(t, 0x18, forceKeyAnim->key);
            if (k[1].frame < 0x4000) {
                float g = KeyAnim_GetRatio(forceKeyAnim, t, 0x18);
                float v = Lerp(k->strength, k[1].strength, g);
                forceKeyAnim->strength = func_089948A0(forceKeyAnim->strength, v * fabs(forceKeyAnim->time - f));
                if (!(forceKeyAnim->strength <= k[1].strength))
                    forceKeyAnim->strength = k[1].strength;
            } else {
                forceKeyAnim->strength = func_089948A0(forceKeyAnim->strength, k->strength * fabs(forceKeyAnim->time - f));
            }
        }
    }
}
}
