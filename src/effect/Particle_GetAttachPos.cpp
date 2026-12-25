#include "game/vec.h"
#include "game/model.h"
#include "game/particle.h"
#include "game/bone_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/vfpu_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Node {
    char pad0[0x30];
    float x, y, z;
} Node;

typedef struct Emitter {
    int f0;
    int name;
    char pad8[0xCD];
    unsigned char b0 : 1, mode : 2, b3 : 5;
} Emitter;

void Particle_GetAttachPos(Particle *particle, Vec3 *out, Emitter *emitter, int unused, Model *model)
{
    unsigned char mode = emitter->mode;
    Model *md;
    Vec3 v;
    void *w;
    int id;
    if (!mode) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    md = (Model *)EffectContext_GetEffect();
    v = model ? particle->previousPosition : particle->position;
    id = PositionKeys_GetAttachKind((char *)emitter->name);
    switch (id) {
    case 6: {
        Particle *q = (Particle *)ParticlePool_Get(particle->parent);
        if (q) {
            Node *node = (Node *)ParticlePool_GetMatrixOrNull(q->node);
            Vec3 t;
            float x = node->x, y = node->y, z = node->z;
            Vfpu_Vec3Set(&t, x, y, z);
            Vfpu_Vec3Add(&v, &v, &t);
        }
        break;
    }
    case 21:
        w = md->motions[27];
        if (w) {
            if (mode == 1) {
                Vec3 t;
                Model_GetPosition((Model *)w, &t);
                Vfpu_Vec3Add(&v, &t, &v);
            } else if (mode == 2) {
                Mat4A t;
                Model_GetRotation((char **)w, &t);
                Mat4_TransformPoint((float *)&v, (const float *)&v, (const float *)&t);
            }
        }
        break;
    default:
        if ((unsigned)id >= 0x1A && (unsigned)id < 0x402) {
            w = md->motions[27];
            if (w) {
                if (mode == 1) {
                    Vec3A t;
                    Bone_LoadPositionOrZero(&t, (int)w, id - 0x1A);
                    Vfpu_Vec3Add(&v, (Vec3 *)&t, &v);
                } else if (mode == 2) {
                    Mat4A t;
                    Bone_LoadRotation(&t, (int)w, id - 0x1A);
                    Mat4_TransformPoint((float *)&v, (const float *)&v, (const float *)&t);
                }
            }
        }
        break;
    }
    *out = v;
}
#ifdef __cplusplus
}
#endif
