#include "game/actor_funcs.h"
#include "game/actor_motion.h"
#include "game/angle_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/field_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/libc_funcs.h"
#include "game/look_at_funcs.h"
#include "game/look_at_globals.h"
#include "game/look_turn_funcs.h"
#include "game/mat4_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_keys_funcs.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern void *func_0881037C(void *);
extern char D_08A2D478[1];
double func_089952BC(double);
extern const int D_089A85A8[1];
extern const int D_089A8584[1];
extern const int D_089A8594[1];
extern const int D_089A859C[1];
extern const int D_089A85B4[1];
extern const int D_089A85CC[1];
extern float D_089A8530;
extern float D_089A8534;
extern float D_08A282D0;
extern float D_08A282D4;
}

struct V4 {
    float x, y, z, w;

    void Set(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct Entry {
    int p[4];
    V4 v;
};

extern "C" {
extern Entry D_08A274C0[11];
extern Entry D_08A27620[12];
extern Entry D_08A277A0[15];
extern Entry D_08A27980[5];
extern Entry D_08A27A20[16];
extern Entry D_08A27C20[12];
extern Entry D_08A27DA0[7];
extern Entry D_08A27E80[2];
extern Entry D_08A27EC0[4];
extern Entry D_08A27F40[4];
extern Entry D_08A27FC0[8];
extern Entry D_08A280C0[8];
extern Entry D_08A281C0[5];
extern Entry D_08A28260[3];
}

void LookAt_StaticInitTables(void)
{
    D_08A274C0[0].v.Set(0.0f, 0.0f, 0.0f, 3.14f);
    V4 *v = &D_08A274C0[1].v;
    v->Set(-0.998f, 0.0f, 0.071f, 3.14f);
    {
        V4 *v = &D_08A274C0[2].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[3].v;
        v->Set(-0.998f, 0.0f, 0.063f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[4].v;
        v->Set(0.94f, 0.0f, 0.341f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[5].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[6].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[7].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[8].v;
        v->Set(-0.978f, 0.0f, 0.208f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[9].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A274C0[10].v;
        v->Set(-0.989f, 0.0f, 0.148f, 3.14f);
    }
    D_08A27620[0].v.Set(0.0f, 0.0f, 0.0f, 3.14f);
    {
        V4 *v = &D_08A27620[1].v;
        v->Set(-0.89f, 0.0f, 0.456f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[2].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[3].v;
        v->Set(-0.972f, 0.0f, 0.237f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[4].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[5].v;
        v->Set(0.993f, 0.54f, -0.117f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[6].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[7].v;
        v->Set(0.901f, -0.38f, -0.433f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[8].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[9].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[10].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27620[11].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    D_08A277A0[0].v.Set(0.0f, 0.0f, 0.0f, 3.14f);
    {
        V4 *v = &D_08A277A0[1].v;
        v->Set(-0.99f, 0.0f, 0.14f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[2].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[3].v;
        v->Set(-1.0f, 0.0f, 0.024f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[4].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[5].v;
        v->Set(-0.988f, 0.0f, -0.156f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[6].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[7].v;
        v->Set(0.882f, 0.0f, 0.472f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[8].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[9].v;
        v->Set(0.837f, 0.0f, 0.547f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[10].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[11].v;
        v->Set(-0.977f, 0.0f, 0.215f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[12].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[13].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A277A0[14].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    D_08A27980[0].v.Set(-0.999f, 0.0f, -0.05f, 3.14f);
    {
        V4 *v = &D_08A27980[1].v;
        v->Set(-0.949f, 0.0f, 0.314f, 3.14f);
    }
    {
        V4 *v = &D_08A27980[2].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27980[3].v;
        v->Set(1.0f, 0.0f, 0.008f, 3.14f);
    }
    {
        V4 *v = &D_08A27980[4].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    D_08A27A20[0].v.Set(-1.0f, 0.0f, 0.024f, 3.14f);
    {
        V4 *v = &D_08A27A20[1].v;
        v->Set(-0.938f, 0.0f, 0.347f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[2].v;
        v->Set(-0.987f, 0.0f, 0.163f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[3].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[4].v;
        v->Set(0.972f, 0.0f, -0.237f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[5].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[6].v;
        v->Set(1.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[7].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[8].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[9].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[10].v;
        v->Set(-0.912f, 0.0f, 0.41f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[11].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[12].v;
        v->Set(0.747f, 0.0f, -0.665f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[13].v;
        v->Set(0.999f, 0.0f, -0.047f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[14].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27A20[15].v;
        v->Set(-0.947f, 0.0f, -0.321f, 3.14f);
    }
    D_08A27C20[0].v.Set(0.0f, 0.0f, 0.0f, 3.14f);
    {
        V4 *v = &D_08A27C20[1].v;
        v->Set(-1.0f, 0.0f, 0.008f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[2].v;
        v->Set(-0.837f, 0.0f, 0.547f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[3].v;
        v->Set(-0.819f, 0.0f, 0.574f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[4].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[5].v;
        v->Set(1.0f, 0.0f, -0.008f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[6].v;
        v->Set(0.984f, 0.0f, 0.178f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[7].v;
        v->Set(0.996f, 0.0f, -0.094f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[8].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[9].v;
        v->Set(-1.0f, 0.0f, 0.016f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[10].v;
        v->Set(-0.988f, 0.0f, -0.156f, 3.14f);
    }
    {
        V4 *v = &D_08A27C20[11].v;
        v->Set(-0.966f, 0.0f, -0.259f, 3.14f);
    }
    D_08A27DA0[0].v.Set(0.0f, 0.0f, 0.0f, 3.14f);
    {
        V4 *v = &D_08A27DA0[1].v;
        v->Set(-0.997f, 0.0f, 0.079f, 3.14f);
    }
    {
        V4 *v = &D_08A27DA0[2].v;
        v->Set(-0.92f, 0.0f, 0.391f, 3.14f);
    }
    {
        V4 *v = &D_08A27DA0[3].v;
        v->Set(-0.94f, 0.0f, 0.341f, 3.14f);
    }
    {
        V4 *v = &D_08A27DA0[4].v;
        v->Set(0.99f, 0.0f, 0.138f, 3.14f);
    }
    {
        V4 *v = &D_08A27DA0[5].v;
        v->Set(0.964f, 0.0f, 0.266f, 3.14f);
    }
    {
        V4 *v = &D_08A27DA0[6].v;
        v->Set(0.997f, 0.0f, 0.079f, 3.14f);
    }
    D_08A27E80[0].v.Set(0.992f, 0.0f, 0.125f, 3.14f);
    {
        V4 *v = &D_08A27E80[1].v;
        v->Set(0.995f, 0.0f, -0.102f, 3.14f);
    }
    D_08A27EC0[0].v.Set(1.0f, -1.0f, -0.008f, 3.14f);
    {
        V4 *v = &D_08A27EC0[1].v;
        v->Set(0.966f, -1.0f, 0.259f, 3.14f);
    }
    {
        V4 *v = &D_08A27EC0[2].v;
        v->Set(0.801f, -1.0f, -0.599f, 3.14f);
    }
    {
        V4 *v = &D_08A27EC0[3].v;
        v->Set(0.956f, 0.0f, 0.294f, 3.14f);
    }
    D_08A27F40[0].v.Set(0.707f, 1.0f, 0.707f, 3.14f);
    {
        V4 *v = &D_08A27F40[1].v;
        v->Set(1.0f, -1.0f, -0.016f, 3.14f);
    }
    {
        V4 *v = &D_08A27F40[2].v;
        v->Set(0.949f, 0.0f, 0.314f, 3.14f);
    }
    {
        V4 *v = &D_08A27F40[3].v;
        v->Set(0.996f, 0.0f, 0.086f, 3.14f);
    }
    D_08A27FC0[0].v.Set(0.0f, 1.0f, 0.0f, 3.14f);
    {
        V4 *v = &D_08A27FC0[1].v;
        v->Set(0.0f, -1.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27FC0[2].v;
        v->Set(0.0f, 0.5f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A27FC0[3].v;
        v->Set(0.0f, -0.5f, 0.0f, 3.1f);
    }
    {
        V4 *v = &D_08A27FC0[4].v;
        v->Set(0.707f, 0.0f, 0.707f, 3.14f);
    }
    {
        V4 *v = &D_08A27FC0[5].v;
        v->Set(0.707f, 0.0f, -0.707f, 3.14f);
    }
    {
        V4 *v = &D_08A27FC0[6].v;
        v->Set(0.707f, 0.0f, 0.707f, 3.14f);
    }
    {
        V4 *v = &D_08A27FC0[7].v;
        v->Set(0.753f, 0.0f, -0.658f, 3.14f);
    }
    D_08A280C0[0].v.Set(0.0f, 0.0f, 0.0f, 3.14f);
    {
        V4 *v = &D_08A280C0[1].v;
        v->Set(0.0f, 0.0f, 0.0f, 3.14f);
    }
    {
        V4 *v = &D_08A280C0[2].v;
        v->Set(0.997f, 0.0f, -0.079f, 3.14f);
    }
    {
        V4 *v = &D_08A280C0[3].v;
        v->Set(1.0f, 0.0f, -0.008f, 3.14f);
    }
    {
        V4 *v = &D_08A280C0[4].v;
        v->Set(1.0f, 0.48f, 0.032f, 3.14f);
    }
    {
        V4 *v = &D_08A280C0[5].v;
        v->Set(0.954f, 0.0f, 0.3f, 3.14f);
    }
    {
        V4 *v = &D_08A280C0[6].v;
        v->Set(1.0f, 0.0f, 0.016f, 3.14f);
    }
    {
        V4 *v = &D_08A280C0[7].v;
        v->Set(1.0f, 0.0f, 0.016f, 3.14f);
    }
    D_08A281C0[0].v.Set(0.899f, 0.0f, -0.439f, 3.14f);
    {
        V4 *v = &D_08A281C0[1].v;
        v->Set(1.0f, 0.0f, 0.024f, 3.14f);
    }
    {
        V4 *v = &D_08A281C0[2].v;
        v->Set(0.998f, 0.0f, -0.071f, 3.14f);
    }
    {
        V4 *v = &D_08A281C0[3].v;
        v->Set(1.0f, 0.0f, 0.016f, 3.14f);
    }
    {
        V4 *v = &D_08A281C0[4].v;
        v->Set(-0.637f, 0.48f, 0.771f, 3.14f);
    }
    D_08A28260[0].v.Set(0.956f, 0.0f, -0.294f, 3.14f);
    {
        V4 *v = &D_08A28260[1].v;
        v->Set(1.0f, 0.0f, 0.008f, 3.14f);
    }
    {
        V4 *v = &D_08A28260[2].v;
        v->Set(1.0f, 0.0f, 0.0f, 3.14f);
    }
}

static inline void ClearXYZ(Vec4 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

ActorMotion *LookAt_Ctor(ActorMotion *motion)
{
    motion->vtable = LookAt_vtable;
    motion->model = 0;
    motion->actor = 0;
    LookTurn_Ctor(&motion->x);
    LookTurn_Ctor(&motion->y);
    LookTurn_Ctor(&motion->z);
    Mat4 *headBone = &motion->headBone;
    ClearXYZ(&motion->ownerPos);
    ClearXYZ(&motion->ownerRot);
    ClearXYZ(&motion->fC0);
    ClearXYZ(&motion->offset);
    ClearXYZ(&motion->position);
    ClearXYZ(&motion->rotation);
    ClearXYZ(&motion->targetPoint);
    Mat4 *bone2 = &motion->bone2;
    Mat4 *bone3 = &motion->bone3;
    Mat4 *headMatrix = &motion->headMatrix;
    ClearXYZ(&motion->target);
    motion->state = -1;
    motion->savedState = -1;
    motion->mode = -1;
    motion->bodyTurned = 0;
    motion->rangeSq = 9.0f;
    motion->savedRangeSq = 9.0f;
    motion->flags = 0;
    motion->ignoreRange = 0;
    motion->hasTarget = 1;
    motion->disabled = 0;
    motion->savedDisabled = 0;
    motion->held = 0;
    motion->active = 0;
    motion->suspended = 0;
    Vfpu_Mat4Identity(headBone);
    Vfpu_Mat4Identity(bone2);
    Vfpu_Mat4Identity(bone3);
    Vfpu_Mat4Identity(headMatrix);
    motion->f250 = 0.0f;
    motion->f254 = 0.0f;
    motion->f258 = 0.0f;
    motion->f25C = 0.0f;
    motion->f260 = 0.0f;
    func_0881037C(motion->f264);
    motion->motionId = -1;
    motion->pendingFlags = 0;
    MotionKeys_Ctor((MotionKeys *)motion->motionKeys);
    return motion;
}

void LookAt_Dtor(ActorMotion *motion, int f)
{
    if (motion) {
        motion->vtable = (void *)LookAt_vtable;
        MotionKeys_Dtor((MotionKeys *)&motion->motionKeys, 2);
        motion->vtable = (void *)D_08A2D478;
        if (f & 1)
            Mem_Free(motion);
    }
}

void LookAt_Release(ActorMotion *motion)
{
}

static inline void SetForward(Vec4 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 1.0f;
}

static inline void RotateForward(Vec4 *direction, const Vec4 *rotation)
{
    Vec4 vector;
    Mat4 matrix;
    SetForward(&vector);
    vector.w = 1.0f;
    Vec4 *axis = &vector;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, rotation->y);
    Vfpu_Mat4TransformVec4(axis, &matrix, axis);
    direction->x = vector.x;
    direction->z = vector.z;
}

void LookAt_RefreshTarget(ActorMotion *motion, const Vec4 *position, const Vec4 *rotation)
{
    if (motion->charaId >= 0) {
        Vec4 forward __attribute__((aligned(16)));
        Vec4 angles;
        LookAt_UpdateTarget(motion, (const Pos3W *)position, (const Pos3W *)rotation);
        Vec4 *direction = &forward;
        SetForward(direction);
        RotateForward(&forward, rotation);
        angles.x = 0.0f;
        LookAt_GetAngle(0, (const Vec3 *)&motion->position, (const Vec3 *)position, rotation, &angles.x);
        angles.y = 0.0f;
        LookAt_GetAngle(1, (const Vec3 *)&motion->position, (const Vec3 *)position, rotation, &angles.y);
        LookAt_ReadHeadPose(motion, (int)motion->model);
        motion->x.goal = motion->offset.x;
        motion->y.goal = motion->offset.y;
    }
}

void LookAt_SetPendingFlag1(ActorMotion *actorMotion)
{
    actorMotion->pendingFlags |= 1;
}

void LookAt_ClearPendingFlag1(ActorMotion *actorMotion)
{
    actorMotion->pendingFlags &= ~1;
}

#define F(T, o) (*(T *)((char *)p + (o)))

void LookAt_Suspend(void *p)
{
    if (!F(unsigned char, 0x242)) {
        F(int, 0x224) = F(int, 0x220);
        F(float, 0x234) = F(float, 0x230);
        LookAt_SetHold((ActorMotion *)p);
        F(unsigned char, 0x241) = 0;
        F(unsigned char, 0x23F) = F(unsigned char, 0x23E);
        LookAt_SetRange((ActorMotion *)p, 1000.0f);
        F(unsigned char, 0x23E) = 0;
        F(int, 0x220) = 3;
        F(float, 0x210) = 0.0f;
        F(float, 0x214) = 0.0f;
        F(float, 0x218) = 0.0f;
        F(unsigned char, 0x23C) = 1;
        F(unsigned char, 0x242) = 1;
        LookAt_ReadHeadPose((ActorMotion *)p, F(int, 4));
    }
}

void LookAt_Reset(ActorMotion *motion)
{
    float temp_f13;
    float temp_f14;

    temp_f13 = motion->offset.x;
    temp_f14 = motion->offset.y;
    motion->x.origin = temp_f13;
    motion->x.goal = temp_f13;
    motion->x.current = 0.0f;
    motion->y.origin = temp_f14;
    motion->y.goal = temp_f14;
    motion->y.current = 0.0f;
    LookAt_SetRange(motion, 3.0f);
    LookAt_SetMode(motion, -1);
}

void LookAt_SetMode(ActorMotion *motion, int state)
{
    motion->state = state;
}

void LookAt_StartMode(ActorMotion *state, int mode, const Vec3W *position, const Vec3W *vector)
{
    state->state = mode;
    (*(Vec3W *)&state->position) = *position;
    (*(Vec3W *)&state->rotation) = *vector;
    LookAt_RefreshTarget(state, (const Vec4 *)((Vec3W *)&state->ownerPos), (const Vec4 *)((Vec3W *)&state->ownerRot));
}

void LookAt_SetActorTarget(ActorMotion *motion, int mode)
{
    motion->mode = mode;
    motion->state = 2;
    motion->active = 1;
}

void LookAt_StartActorTarget(ActorMotion *state, int mode, const Vec3W *position, const Vec3W *vector)
{
    state->mode = mode;
    (*(Vec3W *)&state->position) = *position;
    (*(Vec3W *)&state->rotation) = *vector;
    state->active = 1;
    LookAt_RefreshTarget(state, (const Vec4 *)((Vec3W *)&state->ownerPos), (const Vec4 *)((Vec3W *)&state->ownerRot));
}

void LookAt_SetRange(ActorMotion *motion, float x0)
{
    motion->rangeSq = (x0 * x0);
}

void LookAt_SetPointTarget(ActorMotion *motion, Vec3W *v)
{
    (*(Vec3W *)&motion->targetPoint) = *v;
    motion->state = 1;
    motion->active = 1;
}

void LookAt_Disable(ActorMotion *motion)
{
    motion->disabled = 1;
}

void LookAt_Enable(ActorMotion *motion)
{
    motion->disabled = 0;
}

void LookAt_EnablePitch(ActorMotion *motion)
{
    motion->flags &= ~1;
}

void LookAt_DisablePitch(ActorMotion *motion)
{
    motion->flags |= 1;
}

void LookAt_EnableYaw(ActorMotion *motion)
{
    motion->flags &= ~2;
}

void LookAt_DisableYaw(ActorMotion *motion)
{
    motion->flags |= 2;
}

void LookAt_ClearHold(ActorMotion *motion)
{
    motion->flags &= ~4;
}

void LookAt_SetHold(ActorMotion *motion)
{
    motion->flags |= 4;
}

void LookAt_ClearTurning(ActorMotion *motion)
{
    motion->flags &= ~8;
}

void LookAt_SetTurning(ActorMotion *motion)
{
    motion->flags |= 8;
}

void LookAt_EnableBody(ActorMotion *motion)
{
    motion->flags &= ~0x20;
}

void LookAt_DisableBody(ActorMotion *motion)
{
    motion->flags |= 0x20;
}

void LookAt_UseActorMatrix(ActorMotion *actorMotion)
{
    actorMotion->flags &= ~0x40;
}

void LookAt_UseBoneMatrix(ActorMotion *actorMotion)
{
    actorMotion->flags |= 0x40;
}

struct Ax {
    float cur;
    char p4[8];
    int time, elapsed;
    float from, to, off;
    int mode;
    char p24[0xC];
};

struct S0 {
    char p[0x10];
    struct Ax a[2];
    char q[0x160];
    float d[2];
    char p1D8[0x38];
    float targetX, targetY, targetZ;
    int f21C, state;
    char p224[0x1D];
    unsigned char active;
};

inline void Start(struct Ax *a, float to, int time, int mode, const float &d)
{
    a->elapsed = 0;
    a->time = time;
    a->mode = mode;
    a->from = a->cur;
    a->to = to;
    a->off = d + a->cur;
}

void LookAt_SetAngles(ActorMotion *actorMotion, int time, int mode, float x, float y, float z)
{
    S0 *s = (S0 *)actorMotion;
    int k = 3;
    s->targetX = x;
    s->targetY = y;
    s->targetZ = z;
    s->state = k;
    s->active = 1;
    float tx = x;
    Start(&s->a[0], tx, time, mode, s->d[0]);
    float ty = y;
    Start(&s->a[1], ty, time, mode, s->d[1]);
    if (time <= 0) {
        s->a[0].cur = tx;
        s->a[1].cur = ty;
    }
}

void LookAt_SyncToPose(ActorMotion *motion)
{
    LookAt_ReadHeadPose(motion, motion->model);
    LookAt_ResetTurns(motion);
    LookAt_ReadBodyYaw(motion);
}

void LookAt_Hold(ActorMotion *motion)
{
    motion->held = 1;
}

void LookAt_Unhold(ActorMotion *motion)
{
    motion->held = 0;
}

int LookAt_IsTurnDone(ActorMotion *motion)
{
    int var_s1;

    var_s1 = 0;
    if ((LookTurn_IsDone(&motion->y) != 0) && (LookTurn_IsDone(&motion->x) != 0)) {
        var_s1 = 1;
    }
    return var_s1 & 0xFF;
}

struct Mat {
    Vec4A a, b, c, d;
};

struct IMat {
    int m[16];
};

struct Bone {
    char p00[4];
    void *model, *actor;
    float xOrigin;
    char p10[0x2C];
    float yOrigin;
    char p40[0x150];

    union {
        Mat world;
        IMat raw;
    };

    float offsetX, offsetY, offsetZ;
    char p1DC[0x5C];
    int flags;
    unsigned char force;
};

extern "C" {
IMat Actor_GetHeadMatrix(void *);
}

inline void UpdR(Bone *bone, float &dst, float &out, float v)
{
    if (!(Angle_AbsDiff(v, dst) < 1.5f) || (bone->flags & 4) || bone->force) {
        dst = v;
        out = v;
    }
}

void LookAt_ReadHeadPose(ActorMotion *bone, int on)
{
    if (!on)
        return;
    Mat t;
    Mat *w = &((Bone *)bone)->world;
    Vfpu_Mat4Identity(w);
    if (((Bone *)bone)->actor && !(((Bone *)bone)->flags & 4))
        *(IMat *)w = Actor_GetHeadMatrix(((Bone *)bone)->actor);
    else
        Model_GetWorldMatrixById((Model *)(((Bone *)bone)->model), 4, w);
    if (w) {
        t.a = w->a;
        t.b = ((Bone *)bone)->world.b;
        t.c = ((Bone *)bone)->world.c;
        t.d = ((Bone *)bone)->world.d;
    }
    float a = Angle_Wrap360(Angle_ToDeg(Mat4_GetPitch((const Mat4 *)&t)));
    UpdR((Bone *)bone, ((Bone *)bone)->offsetX, ((Bone *)bone)->xOrigin, a);
    if (w) {
        t.a = w->a;
        t.b = ((Bone *)bone)->world.b;
        t.c = ((Bone *)bone)->world.c;
        t.d = ((Bone *)bone)->world.d;
    }
    a = Angle_Wrap360(Angle_ToDeg(Mat4_GetYaw(&t)));
    UpdR((Bone *)bone, ((Bone *)bone)->offsetY, ((Bone *)bone)->yOrigin, a);
    if (w) {
        t.a = w->a;
        t.b = ((Bone *)bone)->world.b;
        t.c = ((Bone *)bone)->world.c;
        t.d = ((Bone *)bone)->world.d;
    }
    float v = func_089952BC(Angle_ToDeg(Mat4_GetRoll(&t)));
    if (!(Angle_AbsDiff(v, ((Bone *)bone)->offsetZ) < 1.5f) || (((Bone *)bone)->flags & 4) || ((Bone *)bone)->force)
        ((Bone *)bone)->offsetZ = v;
}

void LookAt_UpdateTargetStub(ActorMotion *actorMotion)
{
}

void LookAt_SyncBody(ActorMotion *motion)
{
    int r0 = LookAt_IsMotionAllowed(motion);
    if (r0 == 0) {
        return;
    }
    int r1 = LookAt_IsBodyAllowed(motion);
    if (r1 == 0) {
        return;
    }
    LookAt_ReadBodyYaw(motion);
}

void LookAt_ApplyPendingSync(ActorMotion *motion)
{
    if (!((motion->pendingFlags & 0x10) == 0)) {
        if (!(motion->model == 0)) {
            LookAt_ReadHeadPose(motion, motion->model);
            LookAt_ResetTurns(motion);
            LookAt_ReadBodyYaw(motion);
        }
        motion->pendingFlags = (motion->pendingFlags & -17);
    }
}

inline signed char *inline_fn(void *arg0)
{
    return ((signed char *)arg0) + 0x28;
}

void LookAt_ResetTurns(ActorMotion *motion)
{
    motion->x.origin = (float)motion->offset.x;
    motion->x.current = 0.0f;
    motion->x.elapsed = 0;
    motion->x.duration = 0;
    motion->x.start = 0.0f;
    *((float *)(((signed char *)motion) + ((unsigned short)0x2C))) = 0.0f;
    motion->x.goal = 0.0f;
    *((float *)inline_fn(motion)) = 0;
    motion->y.origin = (float)motion->offset.y;
    motion->y.current = 0.0f;
    motion->y.elapsed = 0;
    motion->y.duration = 0;
    motion->y.start = 0.0f;
    motion->y.base = 0;
    motion->y.goal = 0.0f;
    motion->y.target = 0.0f;
}

void LookAt_ReadBodyYaw(ActorMotion *motion)
{
    float m[16];
    int k = Model_FindBoneIndex((Model *)motion->model, 2);
    Model_GetBoneWorldMatrix((Model *)motion->model, (void *)k, m);
    motion->z.origin = Mat4_GetYaw(m) * 57.29578f;
    motion->z.current = 0.0f;
}

float LookAt_GetMatrixYawDeg(Bone *bone, int a)
{
    return Mat4_GetYaw((void *)a) * 57.29578f;
}

void LookAt_ApplyBones(ActorMotion *motion, Model *model)
{
    LookAt_ReadHeadPose(motion, (int)model);
    if ((((motion->flags & 2) == 0) && ((motion->flags & 8) == 0)) && (motion->hasTarget == '\x01')) {
        LookAt_ApplyBody((Bone *)motion);
    } else {
        LookAt_SyncBody(motion);
    }
    LookAt_ApplyHead(motion);
}

void LookAt_SkipBonesStubA(ActorMotion *actorMotion, Model *model)
{
}

void LookAt_SkipBonesStubB(ActorMotion *actorMotion, Model *model)
{
}

int LookAt_IsMotionAllowed(ActorMotion *state)
{
    if (!state->model) {
        return 0;
    }

    int mode = state->motionId;
    int valid = 1;
    switch (mode) {
    case 0x36:
    case 0x37:
    case 0x3b:
    case 0x3c:
    case 0x52:
    case 0x3f0:
        valid = 0;
        break;
    case 0x38:
    case 0x39:
    case 0x3a:
    case 0x3d:
    case 0x3e:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
        break;
    }

    if (state->charaId == 0x99 && mode >= 0xAB && mode < 0xAE) {
        valid = 0;
    }
    return valid;
}

int LookAt_IsBodyAllowed(ActorMotion *motion)
{
    int allowed;
    if (!motion->model || (motion->flags & 0x20))
        return 0;
    allowed = 1;
    switch (motion->motionId) {
    case 13:
    case 14:
    case 40:
    case 41:
    case 42:
        allowed = 0;
    }
    if (!allowed)
        LookAt_ReadBodyYaw(motion);
    return allowed;
}

int LookAt_IsActive(ActorMotion *motion)
{
    int temp_a1;
    int temp_a3;
    int var_a2;
    var_a2 = 0;
    if (((((motion->state != (-1)) && (motion->disabled != 1)) && (motion->held != 1)) &&
            (((temp_a3 = *((int *)(((signed char *)motion->actor) + 0x14)), (temp_a3 < 0x39) != 0)) ||
                (temp_a3 >= 0x98))) &&
        (((motion->x.current != 0.0f) || (motion->y.current != 0.0f)) || (motion->state != 3))) {
        var_a2 = 1;
    }
    return var_a2 & 0xFF;
}

void LookAt_GetAngle(int mode, const Vec3 *a, const Vec3 *b, const void *unused, float *out)
{
    switch (mode) {
    case 0:
        *out = Angle_GetPitch(a->x - b->x, a->y - b->y, a->z - b->z);
        break;
    case 1:
        *out = Angle_FromXZ(a->x - b->x, a->y - b->y, a->z - b->z);
        break;
    }
}

void LookAt_FilterTarget(Vec3 *output, const Vec3 *from, const Vec3 *to)
{
    float deltaX = from->x - to->x;
    float distanceX = (float)fabs(deltaX);
    float deltaY = from->y - to->y;
    float distanceY = (float)fabs(deltaY);
    float deltaZ = from->z - to->z;

    output->x = from->x;
    output->y = from->y;
    float distanceZ = (float)fabs(deltaZ);
    output->z = from->z;

    float tolerance = 0.1f;
    if (!(distanceX < tolerance))
        output->x = to->x;
    if (!(distanceY < tolerance))
        output->y = to->y;
    if (!(distanceZ < tolerance))
        output->z = to->z;
}

struct A;

struct Ev {
    char p[0x28];
    int f28;

    short Id() const { return f28 & 0xFFFF; }
};

struct Eo {
    char p[0xC];
    A *actor;
};

inline void Near2(float &v, const float &t)
{
    if (!(__builtin_allegrex_abs_s(v - t) < 0.1f))
        v = t;
}

inline void NearA(float &v, const float &t)
{
    if (!(Angle_AbsDiff(v, t) < 2.0f))
        v = t;
}

void LookAt_UpdateTarget(ActorMotion *motion, const Pos3W *pos, const Pos3W *rot)
{
    Near2(motion->ownerPos.x, pos->x);
    Near2(motion->ownerPos.y, pos->y);
    Near2(motion->ownerPos.z, pos->z);
    Pos3W deg;
    Pos3W *pd = &deg;
    deg.x = rot->x * 57.29578f;
    deg.y = rot->y * 57.29578f;
    deg.z = rot->z * 57.29578f;
    NearA(motion->ownerRot.x, deg.x);
    NearA(motion->ownerRot.y, deg.y);
    NearA(motion->ownerRot.z, deg.z);
    motion->hasTarget = 0;
    switch (motion->state) {
    case 0:
        if (motion->charaId == 0 || motion->charaId == 1 || motion->charaId == 13) {
            if (!Field_IsActive())
                break;
            Ev *e = (Ev *)FieldTrigger_GetCurrent();
            if (!e)
                break;
            Eo *q = (Eo *)AreaShape_FindById(e->Id());
            if (!q)
                break;
            if (!q->actor)
                break;
            Pos3W u, t;
            Pos3W *dst = ((Pos3W *)&motion->position);
            Actor_GetHeadPos((Actor *)q->actor, &t);
            LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)&t);
            *dst = u;
            motion->hasTarget = 1;
        } else {
            A *a = (A *)Actor_FindById(g_Save.playerId);
            if (a) {
                Pos3W u, t;
                Pos3W *dst = ((Pos3W *)&motion->position);
                Actor_GetHeadPos((Actor *)a, &t);
                LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)&t);
                *dst = u;
            }
            motion->hasTarget = 1;
        }
        break;
    case 1: {
        Pos3W u;
        Pos3W *dst = ((Pos3W *)&motion->position);
        LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)((Pos3W *)&motion->targetPoint));
        *dst = u;
        motion->hasTarget = 1;
        break;
    }
    case 2:
        A *a = (A *)Actor_FindById(motion->mode);
        if (a) {
            Pos3W u, t;
            Pos3W *dst = ((Pos3W *)&motion->position);
            Actor_GetHeadPos((Actor *)a, &t);
            LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)&t);
            *dst = u;
            motion->hasTarget = 1;
        }
        break;
    }
    LookAt_UpdateTargetStub(motion);
}

struct __attribute__((aligned(16))) ApplyHeadMat {
    Vec4 a, b, c, pos;
};

void LookAt_ApplyHead(ActorMotion *motion)
{
    if (LookAt_IsMotionAllowed(motion)) {
        int part = 4;
        int bone = Model_FindBoneIndex((Model *)(*(void **)&motion->model), part);
        ApplyHeadMat m;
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

void LookAt_StaticInit(void)
{
    D_08A282D0 = D_089A8530 * 0.125f;
    D_08A282D4 = D_089A8534 / 3.0f;
}
