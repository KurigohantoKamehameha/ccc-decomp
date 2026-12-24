#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/value_anims.h"

extern "C" {
void KeyAnim_Clear(ScaleKeyAnim *);
VecKey *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(ScaleKeyAnim *, int, int);
float Random_FloatHalf(void);
float ScaleKeys_GetScale(int);
float ScaleKeys_GetRandomX(int);
float ScaleKeys_GetRandomY(int);
float ScaleKeys_GetRandomZ(int);
void Vfpu_Vec3Mul(Vec3 *, Vec3 *, Vec3 *);

void ScaleAnim_Init(ScaleKeyAnim *o, int e, int each)
{
    VecKey *k;
    KeyAnim_Clear(o);
    if (!e)
        return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    o->baseScale = k->value;
    if (each) {
        if (ScaleKeys_GetRandomY(e) < 0.0f && ScaleKeys_GetRandomZ(e) < 0.0f) {
            if (ScaleKeys_GetRandomX(e) != 0.0f) {
                float s = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX(e);
                o->scale.z = s;
                o->scale.y = s;
                o->scale.x = s;
                Vfpu_Vec3Mul(&o->baseScale, &o->baseScale, &o->scale);
                o->flags |= 8;
            }
        } else if (ScaleKeys_GetRandomX(e) != 0.0f || ScaleKeys_GetRandomY(e) != 0.0f ||
                   ScaleKeys_GetRandomZ(e) != 0.0f) {
            o->scale.x = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX(e);
            o->scale.y = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomY(e);
            o->scale.z = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomZ(e);
            Vfpu_Vec3Mul(&o->baseScale, &o->baseScale, &o->scale);
            o->flags |= 8;
        }
    }
    if (ScaleKeys_GetScale(e) != 1.0f) {
        Vfpu_Vec3Scale(&o->baseScale, &o->baseScale, ScaleKeys_GetScale(e));
        o->flags |= 4;
    }
    KeyAnim_CheckKeys(o, e, 0x14);
}
}
