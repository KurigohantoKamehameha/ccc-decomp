#include "game/key_anim.h"

extern "C" {
extern float g_EffectStep;
void *KeyAnim_Advance(struct PosKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct PosKeyAnim *, int, int);
void EmitterPosAnim_Interpolate(struct PosKeyAnim *, void *, int, int, void *, float);

void EmitterPosAnim_Update(PosKeyAnim *posKeyAnim, int k)
{
    void *e = KeyAnim_Advance(posKeyAnim, k, 0x14, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(posKeyAnim, k, 0x14);
    if (f == 0.0f)
        return;
    EmitterPosAnim_Interpolate(posKeyAnim, ((char *)&posKeyAnim->position), k, 0x14, e, f);
}
}
