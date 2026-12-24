#include "game/actor.h"

struct V4 { float x, y, z, w; V4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}  };
struct __attribute__((aligned(16))) Mat { union { int m[16]; float f[16]; }; };
extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };

extern "C" {
extern float g_BlinkLeftAngle, g_BlinkRightAngle;
int Blink_GetRandomWait(Actor *);
int Blink_ShouldRepeat(Actor *);
int Model_FindBone(int *, int);
Mat *Model_GetBoneMatrix(int *, int);
void Model_SetBoneMatrix(int *, int, Mat *);
void sceVfpuMatrix4RotX(Mat *, Mat *, float);
}
inline int Pick() { Rng g; return g.next() % 5 + 5; }

extern "C" void Actor_BlinkBone(Actor *actor)
{
    if (actor->resource.motion) {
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
                    int n = Pick();
                    actor->hiStep = 1;
                    actor->hiWait = n;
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
            int bone = Model_FindBone((int *)&actor->resource.flags, 0x320);
            if (bone < 0)
                return;
            Mat *src = Model_GetBoneMatrix((int *)&actor->resource.flags, bone);
            if (!src)
                return;
            if (closed == 1) {
                if (actor->resource.flags & 0x20000) {
                    Mat m = *src;
                    V4 pos(m.f[12], m.f[13], m.f[14], m.f[15]);
                    m.f[12] = m.f[13] = m.f[14] = m.f[15] = 0.0f;
                    sceVfpuMatrix4RotX(&m, &m, g_BlinkLeftAngle);
                    m.f[12] = pos.x;
                    m.f[13] = pos.y;
                    m.f[14] = pos.z;
                    m.f[15] = pos.w;
                    Model_SetBoneMatrix((int *)&actor->resource.flags, bone, &m);
                    actor->blinkApplied = 1;
                } else if (!actor->blinkApplied) {
                    Mat m = *src;
                    V4 pos(m.f[12], m.f[13], m.f[14], m.f[15]);
                    m.f[12] = m.f[13] = m.f[14] = m.f[15] = 0.0f;
                    sceVfpuMatrix4RotX(&m, &m, g_BlinkRightAngle);
                    m.f[12] = pos.x;
                    m.f[13] = pos.y;
                    m.f[14] = pos.z;
                    m.f[15] = pos.w;
                    Model_SetBoneMatrix((int *)&actor->resource.flags, bone, &m);
                    actor->blinkApplied = 1;
                }
            } else
                actor->blinkApplied = 0;
            actor->hiShape = closed;
        }
    }
}
