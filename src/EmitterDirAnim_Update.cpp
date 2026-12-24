#include "game/vec.h"

extern "C" {
struct O {
    int a, b;
    struct Vec3 direction;
    struct Vec3 spread;
};

extern float g_EffectStep;
char *KeyAnim_Advance(struct O *, int, int, float);
float KeyAnim_GetRatio(struct O *, int, int);
void EmitterDirAnim_Interpolate(struct O *, void *, int, int, void *, float);
void Vfpu_Vec2Lerp(struct Vec3 *, void *, void *, float);

void EmitterDirAnim_Update(void *o, int k)
{
    char *e = KeyAnim_Advance((O *)o, k, 0x1C, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((O *)o, k, 0x1C);
    if (f == 0.0f)
        return;
    EmitterDirAnim_Interpolate((O *)o, &((O *)o)->direction, k, 0x1C, e, f);
    Vfpu_Vec2Lerp(&((O *)o)->spread, e + 0x14, e + 0x30, f);
}
}
