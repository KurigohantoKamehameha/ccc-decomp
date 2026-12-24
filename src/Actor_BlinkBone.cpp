#include "game/actor.h"
#include "game/rng.h"

struct Row {
    float x, y, z, w;
    Row(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
};
struct __attribute__((aligned(16))) Matrix {
    union {
        int words[16];
        float m[16];
    };
};

extern "C" {
extern float g_BlinkLeftAngle, g_BlinkRightAngle;
int Blink_GetRandomWait(Actor *);
int Blink_ShouldRepeat(Actor *);
int Model_FindBone(Model *, int);
Matrix *Model_GetBoneMatrix(Model *, int);
void Model_SetBoneMatrix(Model *, int, Matrix *);
void sceVfpuMatrix4RotX(Matrix *, Matrix *, float);
}

inline int GetRepeatWait()
{
    Rng rng;
    return rng.Next() % 5 + 5;
}

extern "C" void Actor_BlinkBone(Actor *actor)
{
    if (actor->model.motion) {
        int closed = 0;
        if (actor->settings->flags & 0x4000) {
            switch (actor->hiMode) {
            case 0:
                switch (actor->hiStep) {
                case 0:
                    closed = 0;
                    actor->hiWait = Blink_GetRandomWait(actor);
                    actor->hiStep++;
                    break;
                case 3:
                    closed = 0;
                    int wait = GetRepeatWait();
                    actor->hiStep = 1;
                    actor->hiWait = wait;
                    break;
                case 1:
                    closed = 0;
                    if (--actor->hiWait <= 0) {
                        actor->hiWait = 2;
                        actor->hiStep++;
                    }
                    break;
                case 2:
                    closed = 1;
                    if (--actor->hiWait <= 0) {
                        if (Blink_ShouldRepeat(actor)) {
                            actor->hiStep = 3;
                            actor->hiAgain = 1;
                        } else {
                            actor->hiAgain = 0;
                            actor->hiStep = 0;
                        }
                    }
                    break;
                }
                break;
            case 1:
                closed = 1;
                break;
            case 2:
                closed = 0;
                break;
            case 3:
                closed = 1;
                break;
            }
            int bone = Model_FindBone(&actor->model, 0x320);
            if (bone < 0)
                return;
            Matrix *matrix = Model_GetBoneMatrix(&actor->model, bone);
            if (!matrix)
                return;
            if (closed == 1) {
                if (actor->model.flags & 0x20000) {
                    Matrix turned = *matrix;
                    Row pos(turned.m[12], turned.m[13], turned.m[14], turned.m[15]);
                    turned.m[12] = turned.m[13] = turned.m[14] = turned.m[15] = 0.0f;
                    sceVfpuMatrix4RotX(&turned, &turned, g_BlinkLeftAngle);
                    turned.m[12] = pos.x;
                    turned.m[13] = pos.y;
                    turned.m[14] = pos.z;
                    turned.m[15] = pos.w;
                    Model_SetBoneMatrix(&actor->model, bone, &turned);
                    actor->blinkApplied = 1;
                } else if (!actor->blinkApplied) {
                    Matrix turned = *matrix;
                    Row pos(turned.m[12], turned.m[13], turned.m[14], turned.m[15]);
                    turned.m[12] = turned.m[13] = turned.m[14] = turned.m[15] = 0.0f;
                    sceVfpuMatrix4RotX(&turned, &turned, g_BlinkRightAngle);
                    turned.m[12] = pos.x;
                    turned.m[13] = pos.y;
                    turned.m[14] = pos.z;
                    turned.m[15] = pos.w;
                    Model_SetBoneMatrix(&actor->model, bone, &turned);
                    actor->blinkApplied = 1;
                }
            } else
                actor->blinkApplied = 0;
            actor->hiShape = closed;
        }
    }
}
