#include "game/key_anim.h"

extern "C" {
extern float g_EffectStep;
void *KeyAnim_Advance(struct PosKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct PosKeyAnim *, int, int);
void EmitterPosAnim_Interpolate(struct PosKeyAnim *, void *, int, int, void *, float);

void EmitterPosAnim_Update(struct PosKeyAnim *o, int k)
{
    void *e = KeyAnim_Advance(o, k, 0x14, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(o, k, 0x14);
    if (f == 0.0f)
        return;
    EmitterPosAnim_Interpolate(o, ((char *)&o->position), k, 0x14, e, f);
}
}
