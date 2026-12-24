#include "game/vec.h"
#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/random_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, int e, int each)
{
    VecKey *k;
    KeyAnim_Clear((KeyAnim *)scaleKeyAnim);
    if (!e)
        return;
    k = (VecKey *)KeyAnim_GetKey(e, 0x14, 0);
    scaleKeyAnim->baseScale = k->value;
    if (each) {
        if (ScaleKeys_GetRandomY((char *)e) < 0.0f && ScaleKeys_GetRandomZ((void *)e) < 0.0f) {
            if (ScaleKeys_GetRandomX((void *)e) != 0.0f) {
                float s = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX((void *)e);
                scaleKeyAnim->scale.z = s;
                scaleKeyAnim->scale.y = s;
                scaleKeyAnim->scale.x = s;
                Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
                scaleKeyAnim->flags |= 8;
            }
        } else if (ScaleKeys_GetRandomX((void *)e) != 0.0f || ScaleKeys_GetRandomY((char *)e) != 0.0f ||
                   ScaleKeys_GetRandomZ((void *)e) != 0.0f) {
            scaleKeyAnim->scale.x = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomX((void *)e);
            scaleKeyAnim->scale.y = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomY((char *)e);
            scaleKeyAnim->scale.z = 1.0f - Random_FloatHalf() * ScaleKeys_GetRandomZ((void *)e);
            Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
            scaleKeyAnim->flags |= 8;
        }
    }
    if (ScaleKeys_GetScale((char *)e) != 1.0f) {
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)e));
        scaleKeyAnim->flags |= 4;
    }
    KeyAnim_CheckKeys((KeyAnim *)scaleKeyAnim, e, 0x14);
}
}
