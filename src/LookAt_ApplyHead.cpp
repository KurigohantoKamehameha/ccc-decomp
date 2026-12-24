#include "game/vec.h"
#include "game/actor_motion.h"
struct __attribute__((aligned(16))) Mat { Vec4 a, b, c, pos; };

extern "C" {
int LookAt_IsMotionAllowed(ActorMotion *);
int Model_FindBoneIndex(void *, int);
void Model_GetBoneWorldMatrix(void *, int, Mat *);
void Model_SetBoneWorldMatrix(void *, int, Mat *);
void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotX(Mat *, Mat *, float);
void sceVfpuMatrix4RotY(Mat *, Mat *, float);
void sceVfpuMatrix4RotZ(Mat *, Mat *, float);
void func_08998C3C(Mat *, Mat *, float);
void Model_RebuildBonesSkipping(void *, int, const void *, int);
extern const int D_089A85A8[1], D_089A8584[1], D_089A8594[1], D_089A859C[1], D_089A85B4[1], D_089A85CC[1];
void LookAt_ApplyHead(ActorMotion *o)
{
    if (LookAt_IsMotionAllowed(o)) {
        int part = 4;
        int bone = Model_FindBoneIndex((*(void * *)&o->model), part);
        Mat m;
        Vec4 pos;
        Model_GetBoneWorldMatrix((*(void * *)&o->model), bone, &m);
        pos = m.pos;
        Vfpu_Mat4Identity(&m);
        if (!((*(int *)&o->flags) & 1)) sceVfpuMatrix4RotX(&m, &m, (o->x.origin + o->x.current) * 0.017453292f);
        else sceVfpuMatrix4RotX(&m, &m, o->offset.x * 0.017453292f);
        if (!((*(int *)&o->flags) & 2)) sceVfpuMatrix4RotY(&m, &m, (o->y.origin + o->y.current) * 0.017453292f);
        else sceVfpuMatrix4RotY(&m, &m, o->offset.y * 0.017453292f);
        sceVfpuMatrix4RotZ(&m, &m, o->offset.z * 0.017453292f);
        func_08998C3C(&m, &m, 0.01f);
        m.pos = pos;
        Model_SetBoneWorldMatrix((*(void * *)&o->model), bone, &m);
        switch (o->f278) {
        case 0x98: Model_RebuildBonesSkipping((*(void * *)&o->model), part, D_089A85A8, 3); break;
        case 1: case 2:
            if (o->y.current <= 5.0f && o->y.current >= -5.0f && o->x.current != 0.0f) Model_RebuildBonesSkipping((*(void * *)&o->model), part, D_089A8584, 4);
            else Model_RebuildBonesSkipping((*(void * *)&o->model), part, 0, 0);
            break;
        case 15: Model_RebuildBonesSkipping((*(void * *)&o->model), part, D_089A8594, 2); break;
        case 3: Model_RebuildBonesSkipping((*(void * *)&o->model), part, D_089A859C, 3); break;
        case 6: case 25: Model_RebuildBonesSkipping((*(void * *)&o->model), part, D_089A85B4, 6); break;
        case 23: case 27: Model_RebuildBonesSkipping((*(void * *)&o->model), part, D_089A85CC, 1); break;

        default: Model_RebuildBonesSkipping((*(void * *)&o->model), part, 0, 0); break;
        }
    }
}
}
