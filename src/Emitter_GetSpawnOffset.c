#include "game/vec.h"

typedef struct Node { char pad[4]; void *bone; void *key; } Node;
typedef struct Joint { char pad[0x134]; Vec3 rot; } Joint;
typedef struct Cam { char pad[0xF8]; void *skel; } Cam;
Cam *EffectContext_GetEffect(void);
int func_089560C8(void *);
int func_089560D4(void *);
int func_089560B4(void *);
float Random_Float01(void);
void Random_VecOnSphere(Mat4A *, float);
void Random_VecInBox(Mat4A *, float *);
void Random_VecOnCircle(Mat4A *, float *);
void Random_VecInSphere(Mat4A *, float *);
void sceVfpuMatrix4Rot(Mat4A *, Mat4A *, Vec3 *);
void Mat4_TransformDir(Mat4A *, Mat4A *, Mat4A *);
void Bone_LoadRotation(Mat4A *, void *, int);
void Emitter_GetSpawnOffset(Node *n, Mat4A *out, Joint *j, float *val, Mat4A *m)
{
    Cam *c = EffectContext_GetEffect();
    int id;
    switch (func_089560C8(n->key)) {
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
    if (func_089560D4(n->key)) {
        id = func_089560B4(n->bone);
        switch (id) {
        case 6:
            if (j) {
                sceVfpuMatrix4Rot(m, m, &j->rot);
                Mat4_TransformDir(out, out, m);
            }
            break;
        case 0x15:
        case 0x16:
            if (c->skel)
                Mat4_TransformDir(out, out, m);
            break;
        default:
            if ((unsigned int)id >= 0x1A && (unsigned int)id < 0x402 && c->skel) {
                Mat4A t;
                Bone_LoadRotation(&t, c->skel, id - 0x1A);
                Mat4_TransformDir(out, out, &t);
            }
            break;
        }
    }
    if (m)
        Mat4_TransformDir(out, out, m);
}
