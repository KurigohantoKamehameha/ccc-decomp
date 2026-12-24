#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/value_anims.h"

extern "C" {
extern float g_ParticleStep;
void *KeyAnim_Advance(struct ScaleKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct ScaleKeyAnim *, int, int);
void ScaleAnim_Interpolate(struct ScaleKeyAnim *, struct Vec3 *, int, int, void *, float);
void Vfpu_Vec3Mul(struct Vec3 *, struct Vec3 *, struct Vec3 *);
float ScaleKeys_GetScale(int);

void ScaleAnim_Update(struct ScaleKeyAnim *o, int k)
{
    void *e = KeyAnim_Advance(o, k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(o, k, 0x14);
    if (f == 0.0f)
        return;
    ScaleAnim_Interpolate(o, &o->baseScale, k, 0x14, e, f);
    if (o->flags & 8)
        Vfpu_Vec3Mul(&o->baseScale, &o->baseScale, &o->scale);
    if (o->flags & 4)
        Vfpu_Vec3Scale(&o->baseScale, &o->baseScale, ScaleKeys_GetScale(k));
}
}
