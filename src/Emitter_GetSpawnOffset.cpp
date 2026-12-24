#include "game/vec.h"
#include "game/emitter.h"
#include "game/effect.h"

extern "C" {
typedef struct Joint {
    char pad[0x134];
    Vec3 rot;
} Joint;

Effect *EffectContext_GetEffect(void);
int ShapeKeys_GetShape(void *);
int ShapeKeys_IsAttachRotated(void *);
int PositionKeys_GetAttachKind(void *);
float Random_Float01(void);
void Random_VecOnSphere(Mat4A *, float);
void Random_VecInBox(Mat4A *, float *);
void Random_VecOnCircle(Mat4A *, float *);
void Random_VecInSphere(Mat4A *, float *);
void sceVfpuMatrix4Rot(Mat4A *, Mat4A *, Vec3 *);
void Mat4_TransformDir(Mat4A *, Mat4A *, Mat4A *);
void Bone_LoadRotation(Mat4A *, void *, int);

void Emitter_GetSpawnOffset(Emitter *n, Mat4A *out, Joint *j, float *val, Mat4A *m)
{
    Effect *c = EffectContext_GetEffect();
    int id;
    switch (ShapeKeys_GetShape((void *)n->shapeKeys)) {
    case 0:
        Random_VecOnSphere(out, Random_Float01() * *val);
        break;
    case 1:
        Random_VecOnSphere(out, *val);
        break;
    case 2:
        Random_VecInBox(out, val);
        break;
    case 3:
        Random_VecOnCircle(out, val);
        break;
    case 4:
        Random_VecInSphere(out, val);
        break;
    }
    if (ShapeKeys_IsAttachRotated((void *)n->shapeKeys)) {
        id = PositionKeys_GetAttachKind((void *)n->positionKeys);
        switch (id) {
        case 6:
            if (j) {
                sceVfpuMatrix4Rot(m, m, &j->rot);
                Mat4_TransformDir(out, out, m);
            }
            break;
        case 0x15:
        case 0x16:
            if (c->skeleton)
                Mat4_TransformDir(out, out, m);
            break;
        default:
            if ((unsigned int)id >= 0x1A && (unsigned int)id < 0x402 && c->skeleton) {
                Mat4A t;
                Bone_LoadRotation(&t, (void *)c->skeleton, id - 0x1A);
                Mat4_TransformDir(out, out, &t);
            }
            break;
        }
    }
    if (m)
        Mat4_TransformDir(out, out, m);
}
}
