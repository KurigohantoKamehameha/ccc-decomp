#include "game/value_anims.h"

extern "C" {
extern float g_ParticleStep;
void *KeyAnim_Advance(struct SpeedKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct SpeedKeyAnim *, int, int);
void SpeedAnim_Interpolate(struct SpeedKeyAnim *, float *, int, int, void *, float);

void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, int k)
{
    void *e = KeyAnim_Advance(speedKeyAnim, k, 0xC, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(speedKeyAnim, k, 0xC);
    if (f == 0.0f)
        return;
    SpeedAnim_Interpolate(speedKeyAnim, &speedKeyAnim->baseSpeed, k, 0xC, e, f);
    speedKeyAnim->baseSpeed *= speedKeyAnim->speed;
}
}
