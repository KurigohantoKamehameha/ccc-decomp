#include "game/addr.h"
#include "game/actor_funcs.h"
#include "game/camera_globals.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/model_funcs.h"
#include "game/cam_track.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/vec_ops.h"
#include "game/force_inline.h"

using namespace vec_ops;

#define F(k) (((float *)script->pc)[k])

struct GameCameraView : GameCamera {
    void SetCamAnimPaused(bool paused) { camAnimPaused = paused; }
};

inline void ParamsSub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

inline void ParamsNormalize(Vec3Copy &o, const Vec3Copy &v)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &v);
    o = r;
}

inline bool IsCamAnimDone()
{
    CamAnim *camAnim = (CamAnim *)AS_POINTER(g_Camera->camAnim);
    if (camAnim)
        return (float)camAnim->length <= g_Camera->camAnimTime;
    return true;
}

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void ReadVector(Script *script, Vec3WA &vector)
{
    vector.x = F(1);
    vector.y = F(2);
    vector.z = F(3);
}

FORCE_INLINE void SkipStringAt(Script *script, int words)
{
    int *pc = script->pc;
    int size = strlen((const char *)(pc + words)) + 1;
    script->pc = AFTER_STRING(pc, size, words);
}

template <class V> FORCE_INLINE void FindPointAhead(Script *script, Vec3WA &point, const V &from, float yaw)
{
    point.x = from.x + sinf(yaw) * F(0);
    point.y = from.y + F(1);
    point.z = from.z + cosf(yaw) * F(0);
}

FORCE_INLINE void FindPointNear(Vec3WA &point, Actor *actor, float x, float y, float z)
{
    point.x = Actor_BackupPos(actor)->x + x;
    point.y = Actor_BackupPos(actor)->y + y;
    point.z = Actor_BackupPos(actor)->z + z;
}

FORCE_INLINE void DollyAlongView(Script *script, Vec3Copy &delta, Vec3Copy &direction)
{
    float distance = F(1);
    ParamsSub(delta, *(Vec3Copy *)&g_Camera->target, *(Vec3Copy *)&g_Camera->eye);
    ParamsNormalize(direction, delta);
    GameCamera_Dolly(g_Camera, (Vec3A *)&direction, distance);
    script->pc += 2;
}

FORCE_INLINE void SetMoveEase(Script *script)
{
    int ease;
    if (script->pc[1] == 0)
        ease = 0;
    else if (script->pc[1] == 1)
        ease = 1;
    else
        ease = 2;
    g_Camera->moveEase = ease;
    g_Camera->flags |= CAMERA_DIRTY;
    script->pc += 2;
}

FORCE_INLINE void SetEyeOffset(Script *script, Vec3WA &offset)
{
    ReadVector(script, offset);
    *(Vec3WA *)&g_Camera->eyeOffset = offset;
    g_Camera->flags |= CAMERA_DIRTY;
    script->pc += 4;
}

FORCE_INLINE void TestModelInView(Script *script, int *&model)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &model);
    SetResult(script, GameCamera_TestModel((char *)g_Camera, (void *)AS_POINTER(*model)));
}

FORCE_INLINE void SetYawRange(Script *script)
{
    float min = F(1);
    float max = F(2);
    g_Camera->yawMin = min;
    g_Camera->yawMax = max;
    g_Camera->flags |= CAMERA_DIRTY;
    script->pc += 3;
}

FORCE_INLINE void StartMoveFromHere(Script *script, Vec3WA &point)
{
    point.x = g_Camera->eye.x;
    point.y = g_Camera->eye.y;
    point.z = g_Camera->eye.z;
    g_Camera->moveFromEye = point;
    g_Camera->flags |= CAMERA_DIRTY;
    point.x = g_Camera->target.x;
    point.y = g_Camera->target.y;
    point.z = g_Camera->target.z;
    g_Camera->moveFromTarget = point;
    g_Camera->flags |= CAMERA_DIRTY;
    script->pc += 1;
}

FORCE_INLINE float PerFrame(float total, int frames)
{
    if (frames > 0)
        return total / (float)frames;
    return 0.0f;
}

FORCE_INLINE void StartOrbitTo(Script *script)
{
    int xFrames = script->pc[1];
    float xAngle = F(2);
    int yFrames = script->pc[3];
    float yAngle = F(4);
    int dollyFrames = script->pc[5];
    float dolly = F(6);
    float dollyStep = 0.0f;
    float xStep = PerFrame(xAngle, xFrames);
    float yStep = PerFrame(yAngle, yFrames);
    dollyStep = PerFrame(dolly, dollyFrames);
    GameCamera_StartOrbit(g_Camera, xFrames, xStep, yFrames, yStep, dollyFrames, dollyStep);
    script->pc += 7;
}

FORCE_INLINE void SwitchMode(Script *script, int *&operand)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &operand);
    int mode = *operand;
    if (mode == CAMERA_MODE_FOLLOW_ON_PATH || mode == CAMERA_MODE_FOLLOW) {
        g_Camera->flags |= CAMERA_APPROACHING;
        g_Camera->approachFrames = 5;
    }
    g_Camera->prevMode = g_Camera->mode;
    g_Camera->mode = mode;
    GameCamera_HaltShake(g_Camera);
}

FORCE_INLINE void PlaceEyeAtActorHead(Script *script, Vec3WA &point, MatrixRows &head)
{
    Actor *actor = Actor_FindByName((char *)(script->pc + 1));
    SkipStringAt(script, 1);
    if (actor) {
        float yaw = Actor_GetYaw(actor);
        Model_GetWorldMatrixById(&actor->model, 2, &head);
        FindPointAhead(script, point, head.position, yaw);
        g_Camera->eye = point;
        g_Camera->flags |= CAMERA_DIRTY;
    }
    script->pc += 2;
}

FORCE_INLINE void PlaceTargetAtActorHead(Script *script, Vec3WA &point, MatrixRows &head)
{
    Actor *actor = Actor_FindByName((char *)(script->pc + 1));
    SkipStringAt(script, 1);
    if (actor) {
        float yaw = Actor_GetYaw(actor);
        Model_GetWorldMatrixById(&actor->model, 2, &head);
        FindPointAhead(script, point, head.position, yaw);
        g_Camera->target = point;
        g_Camera->flags |= CAMERA_DIRTY;
    }
    script->pc += 2;
}

FORCE_INLINE void SetAngles(Script *script, Vec3WA &angles)
{
    angles.x = F(1) * 0.017453292f;
    angles.y = F(2) * 0.017453292f;
    angles.z = F(3) * 0.017453292f;
    g_Camera->angles = angles;
    script->pc += 4;
}

FORCE_INLINE void MoveEyeToObject(Script *script, int *&kind, Vec3WA &point)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &kind);
    FieldObj *fieldObj = FieldObj_FindByName((const char *)(script->pc + 2), *kind);
    if (fieldObj) {
        float yaw = fieldObj->rotation.y;
        FindPointAhead(script, point, fieldObj->position, yaw);
        g_Camera->moveToEye = point;
        g_Camera->flags |= CAMERA_DIRTY;
    }
    SkipStringAt(script, 2);
}

FORCE_INLINE void MoveTargetToObject(Script *script, int *&kind, Vec3WA &point)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &kind);
    FieldObj *fieldObj = FieldObj_FindByName((const char *)(script->pc + 2), *kind);
    if (fieldObj) {
        float yaw = fieldObj->rotation.y;
        FindPointAhead(script, point, fieldObj->position, yaw);
        g_Camera->moveToTarget = point;
        g_Camera->flags |= CAMERA_DIRTY;
    }
    SkipStringAt(script, 2);
}

FORCE_INLINE void PlaceEyeNearActor(Script *script, Vec3WA &point)
{
    float x = F(1);
    float y = F(2);
    float z = F(3);
    Actor *actor = Actor_FindByName((const char *)(script->pc + 4));
    if (actor) {
        FindPointNear(point, actor, x, y, z);
        GameCamera_SetMode(g_Camera, CAMERA_MODE_STILL, 0);
        g_Camera->eye = point;
    }
    script->pc += 4;
    SkipStringReread(script);
}

FORCE_INLINE void PlaceTargetNearActor(Script *script, Vec3WA &point)
{
    float x = F(1);
    float y = F(2);
    float z = F(3);
    Actor *actor = Actor_FindByName((const char *)(script->pc + 4));
    if (actor) {
        FindPointNear(point, actor, x, y, z);
        g_Camera->target = point;
    }
    script->pc += 4;
    SkipStringReread(script);
}

FORCE_INLINE void ApplyCamera(Script *script)
{
    GameCamera_ApplyToCamera(g_Camera);
    GameCamera_BuildView(g_Camera);
    GameCamera_BuildProjection(g_Camera);
    GameCamera_ApplyView(g_Camera);
    GameCamera_ApplyProjection(g_Camera);
    g_Camera->flags |= CAMERA_DIRTY;
    Camera *camera = &g_Camera->camera;
    if (camera) {
        camera->dirty |= 1;
        camera->dirty |= 2;
    }
    script->pc += 1;
}

FORCE_INLINE void SetCameraVector(Script *script, Vec3WA &field, Vec3WA &vector)
{
    ReadVector(script, vector);
    field = vector;
    g_Camera->flags |= CAMERA_DIRTY;
    script->pc += 4;
}

// Vectors stay in the case: as locals of the helpers they change the stack order.
int *ScriptOp_Params(Script *script)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA vector;
        SetCameraVector(script, g_Camera->eye, vector);
        break;
    }
    case 1: {
        Vec3WA vector;
        SetCameraVector(script, g_Camera->target, vector);
        break;
    }
    case 2:
        GameCamera_SetFov(g_Camera, F(1) * 0.017453292f);
        g_Camera->flags |= CAMERA_DIRTY;
        script->pc += 2;
        break;
    case 3: {
        Vec3Copy delta;
        Vec3Copy direction;
        DollyAlongView(script, delta, direction);
        break;
    }
    case 5: {
        Vec3WA vector;
        SetCameraVector(script, g_Camera->moveFromEye, vector);
        break;
    }
    case 6: {
        Vec3WA vector;
        SetCameraVector(script, g_Camera->moveFromTarget, vector);
        break;
    }
    case 7: {
        Vec3WA vector;
        SetCameraVector(script, g_Camera->moveToEye, vector);
        break;
    }
    case 8: {
        Vec3WA vector;
        SetCameraVector(script, g_Camera->moveToTarget, vector);
        break;
    }
    case 9:
        g_Camera->moveFrames = script->pc[1];
        g_Camera->flags |= CAMERA_DIRTY;
        script->pc += 2;
        break;
    case 10:
        SetMoveEase(script);
        break;
    case 11:
        if (!GameCamera_IsMoveDone(g_Camera))
            return 0;
        script->pc += 1;
        break;
    case 12:
        GameCamera_ClearMove(g_Camera);
        script->pc += 1;
        break;
    case 13: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        GameCamera_SetMode(g_Camera, *a, 0);
        break;
    }
    case 14: {
        int *a;
        int *b;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        g_Camera->actorKind = *b;
        g_Camera->flags |= CAMERA_DIRTY;
        break;
    }
    case 15: {
        Vec3WA offset;
        SetEyeOffset(script, offset);
        break;
    }
    case 16:
        GameCamera_SetMode(g_Camera, g_Camera->prevMode, 0);
        script->pc += 1;
        break;
    case 17: {
        int *model;
        TestModelInView(script, model);
        break;
    }
    case 18:
        GameCamera_FaceTarget(g_Camera);
        script->pc += 1;
        break;
    case 19: {
        Vec3WA v;
        ReadVector(script, v);
        g_Camera->pathEyeBase = v;
        script->pc += 4;
        break;
    }
    case 20: {
        Vec3WA v;
        ReadVector(script, v);
        g_Camera->pathTargetOffset = v;
        script->pc += 4;
        break;
    }
    case 21:
        SetYawRange(script);
        break;
    case 22:
        GameCamera_StartShake(g_Camera, script->pc[1], script->pc[2], F(3), F(4));
        script->pc += 5;
        break;
    case 23:
        if (GameCamera_IsShaking(g_Camera))
            return 0;
        script->pc += 1;
        break;
    case 24:
        StartMoveFromHere(script, t);
        break;
    case 25: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        g_Camera->pathId = *a;
        break;
    }
    case 26:
        GameCamera_StartOrbit(g_Camera, script->pc[1], F(2), script->pc[3], F(4), script->pc[5], F(6));
        script->pc += 7;
        break;
    case 27:
        StartOrbitTo(script);
        break;
    case 28:
        if (GameCamera_IsOrbiting(g_Camera))
            return 0;
        script->pc += 1;
        break;
    case 29:
        GameCamera_SetRoll(g_Camera, F(1));
        g_Camera->flags |= CAMERA_DIRTY;
        script->pc += 2;
        break;
    case 30: {
        float a = F(1);
        GameCamera_StartRollStep(g_Camera, script->pc[2], a);
        script->pc += 3;
        break;
    }
    case 31: {
        float a = F(1);
        GameCamera_StartFovStep(g_Camera, script->pc[2], a);
        script->pc += 3;
        break;
    }
    case 32: {
        int *operand;
        SwitchMode(script, operand);
        break;
    }
    case 33:
        // Original bug: only skips one word, so the operand runs as the next command.
        ((GameCameraView *)g_Camera)->SetCamAnimPaused(script->pc[1] != 0);
        script->pc += 1;
        break;
    case 34: {
        if (!IsCamAnimDone())
            return 0;
        script->pc += 1;
        break;
    }
    case 35: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        g_Camera->flags |= *a;
        break;
    }
    case 36:
        GameCamera_StartShakeEx(
            g_Camera, CAMERA_SHAKE_RANDOM_NO_RETURN, script->pc[1], F(2), F(3), F(4), F(5), F(6), F(7));
        script->pc += 8;
        break;
    case 37: {
        Vec3WA point;
        MatrixRows head;
        PlaceEyeAtActorHead(script, point, head);
        break;
    }
    case 38: {
        Vec3WA point;
        MatrixRows head;
        PlaceTargetAtActorHead(script, point, head);
        break;
    }
    case 39: {
        Vec3WA angles;
        SetAngles(script, angles);
        break;
    }
    case 40: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        g_Camera->smoothFrame = *a;
        break;
    }
    case 41: {
        int *kind;
        Vec3WA point;
        MoveEyeToObject(script, kind, point);
        break;
    }
    case 42: {
        int *kind;
        Vec3WA point;
        MoveTargetToObject(script, kind, point);
        break;
    }
    case 43:
        if (g_Camera)
            GameCamera_HaltShake(g_Camera);
        script->pc += 1;
        break;
    case 44: {
        float a = F(1);
        if (g_Camera)
            GameCamera_SetNear(g_Camera, a);
        script->pc += 2;
        break;
    }
    case 45: {
        float a = F(1);
        if (g_Camera)
            GameCamera_SetFar(g_Camera, a);
        script->pc += 2;
        break;
    }
    case 46:
        if (g_Camera)
            GameCamera_SetNear(g_Camera, 0.4f);
        script->pc += 1;
        break;
    case 47:
        if (g_Camera)
            GameCamera_SetFar(g_Camera, 10000.0f);
        script->pc += 1;
        break;
    case 48: {
        Vec3WA point;
        PlaceEyeNearActor(script, point);
        break;
    }
    case 49: {
        Vec3WA point;
        PlaceTargetNearActor(script, point);
        break;
    }
    case 50:
        GameCamera_SetFovNow((Addr)g_Camera, F(1) * 0.017453292f);
        script->pc += 2;
        break;
    case 51:
        GameCamera_SetRollNow((Addr)g_Camera, F(1));
        script->pc += 2;
        break;
    case 52:
        ApplyCamera(script);
        break;
    case 53:
        g_Camera->flags |= CAMERA_SNAP_BEHIND_ACTOR;
        script->pc += 1;
        break;
    }
    return script->pc;
}
