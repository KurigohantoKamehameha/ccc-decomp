#include "game/vec.h"
#include "game/actor_motion.h"

struct __attribute__((aligned(16))) Mat {
    Vec4 a, b, c, pos;
};

extern "C" {
int LookAt_IsMotionAllowed(ActorMotion *);
int Model_FindBoneIndex(void *, int);
void Model_GetBoneWorldMatrix(void *, int, Mat *);
void Model_SetBoneWorldMatrix(void *, int, Mat *);
void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotX(Mat *, Mat *, float);
void sceVfpuMatrix4RotY(Mat *, Mat *, float);
void sceVfpuMatrix4RotZ(Mat *, Mat *, float);
void Vfpu_Mat4Scale(Mat *, Mat *, float);
void Model_RebuildBonesSkipping(void *, int, const void *, int);
extern const int D_089A85A8[1], D_089A8584[1], D_089A8594[1], D_089A859C[1], D_089A85B4[1], D_089A85CC[1];

void LookAt_ApplyHead(ActorMotion *motion)
{
    if (LookAt_IsMotionAllowed(motion)) {
        int part = 4;
        int bone = Model_FindBoneIndex((*(void **)&motion->model), part);
        Mat m;
        Vec4 pos;
        Model_GetBoneWorldMatrix((*(void **)&motion->model), bone, &m);
        pos = m.pos;
        Vfpu_Mat4Identity(&m);
        if (!((*(int *)&motion->flags) & 1))
            sceVfpuMatrix4RotX(&m, &m, (motion->x.origin + motion->x.current) * 0.017453292f);
        else
            sceVfpuMatrix4RotX(&m, &m, motion->offset.x * 0.017453292f);
        if (!((*(int *)&motion->flags) & 2))
            sceVfpuMatrix4RotY(&m, &m, (motion->y.origin + motion->y.current) * 0.017453292f);
        else
            sceVfpuMatrix4RotY(&m, &m, motion->offset.y * 0.017453292f);
        sceVfpuMatrix4RotZ(&m, &m, motion->offset.z * 0.017453292f);
        Vfpu_Mat4Scale(&m, &m, 0.01f);
        m.pos = pos;
        Model_SetBoneWorldMatrix((*(void **)&motion->model), bone, &m);
        switch (motion->charaId) {
        case 0x98:
            Model_RebuildBonesSkipping((*(void **)&motion->model), part, D_089A85A8, 3);
            break;
        case 1:
        case 2:
            if (motion->y.current <= 5.0f && motion->y.current >= -5.0f && motion->x.current != 0.0f)
                Model_RebuildBonesSkipping((*(void **)&motion->model), part, D_089A8584, 4);
            else
                Model_RebuildBonesSkipping((*(void **)&motion->model), part, 0, 0);
            break;
        case 15:
            Model_RebuildBonesSkipping((*(void **)&motion->model), part, D_089A8594, 2);
            break;
        case 3:
            Model_RebuildBonesSkipping((*(void **)&motion->model), part, D_089A859C, 3);
            break;
        case 6:
        case 25:
            Model_RebuildBonesSkipping((*(void **)&motion->model), part, D_089A85B4, 6);
            break;
        case 23:
        case 27:
            Model_RebuildBonesSkipping((*(void **)&motion->model), part, D_089A85CC, 1);
            break;

        default:
            Model_RebuildBonesSkipping((*(void **)&motion->model), part, 0, 0);
            break;
        }
    }
}
}
