#include "game/vec.h"
#include "game/actor_motion.h"
#include "game/look_at_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

struct __attribute__((aligned(16))) Mat {
    Vec4 a, b, c, pos;
};

extern "C" {
extern const int D_089A85A8[1], D_089A8584[1], D_089A8594[1], D_089A859C[1], D_089A85B4[1], D_089A85CC[1];

void LookAt_ApplyHead(ActorMotion *motion)
{
    if (LookAt_IsMotionAllowed(motion)) {
        int part = 4;
        int bone = Model_FindBoneIndex((Model *)(*(void **)&motion->model), part);
        Mat m;
        Vec4 pos;
        Model_GetBoneWorldMatrix((Model *)(*(void **)&motion->model), (void *)bone, &m);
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
        Model_SetBoneWorldMatrix((*(void **)&motion->model), (void *)bone, &m);
        switch (motion->charaId) {
        case 0x98:
            Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, (unsigned int)D_089A85A8, 3);
            break;
        case 1:
        case 2:
            if (motion->y.current <= 5.0f && motion->y.current >= -5.0f && motion->x.current != 0.0f)
                Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, (unsigned int)D_089A8584, 4);
            else
                Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, 0, 0);
            break;
        case 15:
            Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, (unsigned int)D_089A8594, 2);
            break;
        case 3:
            Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, (unsigned int)D_089A859C, 3);
            break;
        case 6:
        case 25:
            Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, (unsigned int)D_089A85B4, 6);
            break;
        case 23:
        case 27:
            Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, (unsigned int)D_089A85CC, 1);
            break;

        default:
            Model_RebuildBonesSkipping((int)(*(void **)&motion->model), part, 0, 0);
            break;
        }
    }
}
}
