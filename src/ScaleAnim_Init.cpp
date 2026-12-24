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

void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, int e, int each)
{
    VecKey *k;
    KeyAnim_Clear(scaleKeyAnim);
    if (!e)
        return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    scaleKeyAnim->baseScale = k->value;
    if (each) {
        if (ScaleKeys_GetRandomY(e) < 0.0f && ScaleKeys_GetRandomZ(e) < 0.0f) {
            if (ScaleKeys_GetRandomX(e) != 0.0f) {
                float s = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX(e);
                scaleKeyAnim->scale.z = s;
                scaleKeyAnim->scale.y = s;
                scaleKeyAnim->scale.x = s;
                Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
                scaleKeyAnim->flags |= 8;
            }
        } else if (ScaleKeys_GetRandomX(e) != 0.0f || ScaleKeys_GetRandomY(e) != 0.0f ||
                   ScaleKeys_GetRandomZ(e) != 0.0f) {
            scaleKeyAnim->scale.x = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX(e);
            scaleKeyAnim->scale.y = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomY(e);
            scaleKeyAnim->scale.z = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomZ(e);
            Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
            scaleKeyAnim->flags |= 8;
        }
    }
    if (ScaleKeys_GetScale(e) != 1.0f) {
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale(e));
        scaleKeyAnim->flags |= 4;
    }
    KeyAnim_CheckKeys(scaleKeyAnim, e, 0x14);
}
}
