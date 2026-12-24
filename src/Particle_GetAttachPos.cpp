#include "game/vec.h"
#include "game/model.h"
#include "game/particle.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Node {
    char pad0[0x30];
    float x, y, z;
} Node;

typedef struct Key {
    int f0;
    int name;
    char pad8[0xCD];
    unsigned char b0 : 1, mode : 2, b3 : 5;
} Key;

Model *EffectContext_GetEffect(void);
int PositionKeys_GetAttachKind(int);
Particle *ParticlePool_Get(int);
Node *ParticlePool_GetMatrixOrNull(int);
void Vfpu_Vec3Set(Vec3 *, float, float, float);
void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void Model_GetPosition(void *, Vec3 *);
void Model_GetRotation(void *, Mat4A *);
void Mat4_TransformPoint(Vec3 *, Vec3 *, Mat4A *);
void Bone_LoadPositionOrZero(Vec3A *, void *, int);
void Bone_LoadRotation(Mat4A *, void *, int);

void Particle_GetAttachPos(Particle *o, Vec3 *out, Key *emitter, int unused, Model *m)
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
    md = EffectContext_GetEffect();
    v = m ? o->previousPosition : o->position;
    id = PositionKeys_GetAttachKind(emitter->name);
    switch (id) {
    case 6: {
        Particle *q = ParticlePool_Get(o->parent);
        if (q) {
            Node *p = ParticlePool_GetMatrixOrNull(q->node);
            Vec3 t;
            float x = p->x, y = p->y, z = p->z;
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
                Model_GetPosition(w, &t);
                Vfpu_Vec3Add(&v, &t, &v);
            } else if (mode == 2) {
                Mat4A t;
                Model_GetRotation(w, &t);
                Mat4_TransformPoint(&v, &v, &t);
            }
        }
        break;
    default:
        if ((unsigned)id >= 0x1A && (unsigned)id < 0x402) {
            w = md->motions[27];
            if (w) {
                if (mode == 1) {
                    Vec3A t;
                    Bone_LoadPositionOrZero(&t, w, id - 0x1A);
                    Vfpu_Vec3Add(&v, (Vec3 *)&t, &v);
                } else if (mode == 2) {
                    Mat4A t;
                    Bone_LoadRotation(&t, w, id - 0x1A);
                    Mat4_TransformPoint(&v, &v, &t);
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
