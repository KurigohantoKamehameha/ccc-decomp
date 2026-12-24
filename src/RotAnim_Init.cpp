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

void RotAnim_Init(RotKeyAnim *o, int e)
{
    VecKey *k;
    KeyAnim_Clear(o);
    if (!e)
        return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    switch (RotationKeys_GetMode(e)) {
    case 0:
        o->velocity.x = 0.0f;
        o->velocity.y = 0.0f;
        o->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ(e);
        break;
    case 2:
        o->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX(e);
        o->velocity.y = 0.0f;
        o->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ(e);
        break;
    default:
        o->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX(e);
        o->velocity.y = Random_FloatSigned() * RotationKeys_GetRandomY(e);
        o->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ(e);
        break;
    }
    o->angles = k->value;
    if (o->velocity.x != 0.0f || o->velocity.y != 0.0f || o->velocity.z != 0.0f) {
        Vfpu_Vec3Add(&o->angles, &o->angles, &o->velocity);
        o->flags |= 8;
    }
    if (RotationKeys_HasRandomScale(e)) {
        o->scale = Random_FloatSigned();
        Vfpu_Vec3Scale(&o->angles, &o->angles, o->scale);
    } else {
        o->scale = 0.0f;
    }
    KeyAnim_CheckKeys(o, e, 0x14);
}
}
