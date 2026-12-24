#include "game/vec.h"
#include "game/emitter.h"
#include "game/effect.h"
#include "game/bone_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/emitter_funcs.h"
#include "game/mat4_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/random_funcs.h"
#include "game/shape_keys_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct Joint {
    char pad[0x134];
    Vec3 rot;
} Joint;

void Emitter_GetSpawnOffset(Emitter *n, Mat4A *out, Particle *particle, Vec3 *val, Mat4A *m)
{
    Effect *c = (Effect *)EffectContext_GetEffect();
    int id;
    switch (ShapeKeys_GetShape((char *)n->shapeKeys)) {
    case 0:
        Random_VecOnSphere(out, Random_Float01() * *((float *)val));
        break;
    case 1:
        Random_VecOnSphere(out, *((float *)val));
        break;
    case 2:
        Random_VecInBox(out, (Vec3 *)((float *)val));
        break;
    case 3:
        Random_VecOnCircle((Vec3 *)out, (float *)val);
        break;
    case 4:
        Random_VecInSphere((Vec3 *)out, (float *)val);
        break;
    }
    if (ShapeKeys_IsAttachRotated((char *)n->shapeKeys)) {
        id = PositionKeys_GetAttachKind((char *)n->positionKeys);
        switch (id) {
        case 6:
            if ((Joint *)particle) {
                sceVfpuMatrix4Rot(m, m, &((Joint *)particle)->rot);
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)m);
            }
            break;
        case 0x15:
        case 0x16:
            if (c->skeleton)
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)m);
            break;
        default:
            if ((unsigned int)id >= 0x1A && (unsigned int)id < 0x402 && c->skeleton) {
                Mat4A t;
                Bone_LoadRotation(&t, (int)((void *)c->skeleton), id - 0x1A);
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)&t);
            }
            break;
        }
    }
    if (m)
        Mat4_TransformDir((float *)out, (const float *)out, (const float *)m);
}
}
