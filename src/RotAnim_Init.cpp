#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/value_anims.h"

extern "C" {
void KeyAnim_Clear(RotKeyAnim *);
VecKey *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(RotKeyAnim *, int, int);
float Random_FloatSigned(void);
int RotationKeys_GetMode(int);
int RotationKeys_HasRandomScale(int);
float RotationKeys_GetRandomX(int);
float RotationKeys_GetRandomY(int);
float RotationKeys_GetRandomZ(int);

void RotAnim_Init(RotKeyAnim *rotKeyAnim, int e)
{
    VecKey *k;
    KeyAnim_Clear(rotKeyAnim);
    if (!e)
        return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    switch (RotationKeys_GetMode(e)) {
    case 0:
        rotKeyAnim->velocity.x = 0.0f;
        rotKeyAnim->velocity.y = 0.0f;
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ(e);
        break;
    case 2:
        rotKeyAnim->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX(e);
        rotKeyAnim->velocity.y = 0.0f;
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ(e);
        break;
    default:
        rotKeyAnim->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX(e);
        rotKeyAnim->velocity.y = Random_FloatSigned() * RotationKeys_GetRandomY(e);
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ(e);
        break;
    }
    rotKeyAnim->angles = k->value;
    if (rotKeyAnim->velocity.x != 0.0f || rotKeyAnim->velocity.y != 0.0f || rotKeyAnim->velocity.z != 0.0f) {
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
        rotKeyAnim->flags |= 8;
    }
    if (RotationKeys_HasRandomScale(e)) {
        rotKeyAnim->scale = Random_FloatSigned();
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
    } else {
        rotKeyAnim->scale = 0.0f;
    }
    KeyAnim_CheckKeys(rotKeyAnim, e, 0x14);
}
}
