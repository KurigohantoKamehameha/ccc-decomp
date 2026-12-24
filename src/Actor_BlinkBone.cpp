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

extern "C" void Actor_BlinkBone(Actor *a)
{
    if (a->resource.motion) {
        int closed = 0;
        if (a->settings->flags & 0x4000) {
            switch (a->hiMode) {
            case 0:
                switch (a->hiStep) {
                case 0:
                    closed = 0;
                    a->hiWait = Blink_GetRandomWait(a);
                    a->hiStep++;
                    break;
                case 3:
                    closed = 0;
                    int n = Pick();
                    a->hiStep = 1;
                    a->hiWait = n;
                    break;
                case 1:
                    closed = 0;
                    if (--a->hiWait <= 0) {
                        a->hiWait = 2;
                        a->hiStep++;
                    }
                    break;
                case 2:
                    closed = 1;
                    if (--a->hiWait <= 0) {
                        if (Blink_ShouldRepeat(a)) {
                            a->hiStep = 3;
                            a->hiAgain = 1;
                        } else {
                            a->hiAgain = 0;
                            a->hiStep = 0;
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
            int bone = Model_FindBone((int *)&a->resource.flags, 0x320);
            if (bone < 0)
                return;
            Mat *src = Model_GetBoneMatrix((int *)&a->resource.flags, bone);
            if (!src)
                return;
            if (closed == 1) {
                if (a->resource.flags & 0x20000) {
                    Mat m = *src;
                    V4 pos(m.f[12], m.f[13], m.f[14], m.f[15]);
                    m.f[12] = m.f[13] = m.f[14] = m.f[15] = 0.0f;
                    sceVfpuMatrix4RotX(&m, &m, g_BlinkLeftAngle);
                    m.f[12] = pos.x;
                    m.f[13] = pos.y;
                    m.f[14] = pos.z;
                    m.f[15] = pos.w;
                    Model_SetBoneMatrix((int *)&a->resource.flags, bone, &m);
                    a->f900 = 1;
                } else if (!a->f900) {
                    Mat m = *src;
                    V4 pos(m.f[12], m.f[13], m.f[14], m.f[15]);
                    m.f[12] = m.f[13] = m.f[14] = m.f[15] = 0.0f;
                    sceVfpuMatrix4RotX(&m, &m, g_BlinkRightAngle);
                    m.f[12] = pos.x;
                    m.f[13] = pos.y;
                    m.f[14] = pos.z;
                    m.f[15] = pos.w;
                    Model_SetBoneMatrix((int *)&a->resource.flags, bone, &m);
                    a->f900 = 1;
                }
            } else
                a->f900 = 0;
            a->hiShape = closed;
        }
    }
}
