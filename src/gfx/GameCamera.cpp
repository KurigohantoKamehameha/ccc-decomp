#include "game/ref.h"
#include "game/addr.h"
#include "game/dispatch.h"
#include "game/game_camera.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/angle_funcs.h"
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/battle_camera_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/camera_params.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/collision_data_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/game_camera_globals.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/mat4_globals.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/pad.h"
#include "game/rng.h"
#include "game/save.h"
#include "game/segment_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/force_inline.h"
#include "game/collision.h"
#include "game/actor_kinds.h"
#ifdef CCC_PORT
#include "free_camera.h"
#include "vibration.h"
#endif

extern "C" {
#ifdef CCC_PORT
void CamAnim_Apply(void *, char *, float *, char *, bool, float);
}

// The PSP passes floats and integers separately, so there the order may differ from the function.
inline void CamAnim_Apply(void *anim, char *view, float *time, char *origin, float angle, unsigned char loop)
{
    CamAnim_Apply(anim, view, time, origin, loop != 0, angle);
}

extern "C" {
#else
void CamAnim_Apply(void *, char *, float *, char *, float, unsigned char);
#endif
extern const double D_089B0358;
extern const double D_089B0360;
extern const double D_089B0368;
}

void *GameCamera_Ctor(GameCamera *camera)
{
    Task_Ctor((Task *)camera, 0);
    camera->vtable = &GameCamera_vtable;
    Camera_Ctor((Camera *)(void *)((char *)&camera->camera));
    GameCamera_Register((Addr)camera);
    return camera;
}

void GameCamera_Dtor(GameCamera *camera, int flag)
{
    if (camera) {
        camera->vtable = (void *)GameCamera_vtable;
        GameCamera_DtorStub(camera);
        Camera_Dtor(((char *)&camera->camera), 2);
        Task_Dtor((Task *)camera, 0);
        if (flag & 1)
            Mem_Free(camera);
    }
}

void GameCamera_Register(Addr camera)
{
    Task_AddChild((Task *)g_RootTask, (Task *)camera);
    Task_SetPriority((Task *)camera, 1);
    GameCamera_Reset((void *)camera);
}

void GameCamera_Reset(void *cameraPtr)
{
    GameCamera *camPtr = (GameCamera *)cameraPtr;
    *(Pos3W *)&camPtr->eye = Pos3W(0, 0, 0);
    *(Pos3W *)&camPtr->target = Pos3W(0, 0, 0);
    *(Pos3W *)&camPtr->angles = Pos3W(0, 0, 0);
    *(Pos3W *)&camPtr->up = Pos3W(0, 1.0f, 0);
    Camera_SetUp(&camPtr->camera, (const Vec3W *)&camPtr->up);
    Camera_SetNear(&camPtr->camera, 0.4f);
    Camera_SetFar(&camPtr->camera, 10000.0f);
    GameCamera_SetFov(camPtr, 0.78539819f);
    camPtr->followRate = 0.25f;
    camPtr->flags = 0;
    camPtr->distance = 8.0f;
    camPtr->smoothDistance = 8.0f;
    camPtr->eyeHeight = 5.0f;
    camPtr->yawMin = 0;
    camPtr->yawMax = 360.0f;
    camPtr->smoothYaw = 0;
    camPtr->smoothFrame = 0;
    camPtr->smoothYawGoal = 0;
    camPtr->angles.y = 3.14159274f;
    camPtr->shakeFrame = -1;
    GameCamera_SetMode(camPtr, CAMERA_MODE_FOLLOW, 0);
    camPtr->battleMode = CAMERA_BATTLE_RESET;
    camPtr->shotId = -1;
    camPtr->shotPriority = -1;
    camPtr->moveEase = CAMERA_EASE_LINEAR;
    camPtr->actorKind = ACTOR_KIND_PLAYER;
    *(Pos3W *)&camPtr->eyeOffset = Pos3W(0, 0, 0);
    camPtr->pathId = 0;
    camPtr->viewMode = 0;
    camPtr->aroundAngle = 0;
    camPtr->lastRandomShot = -1;
    for (unsigned int i = 0; i < 8; ++i)
        camPtr->blendShots[i] = -1;
    for (unsigned int i = 0; i < 8; i++)
        camPtr->blendRates[i] = 0.25f;
    camPtr->roll = 0;
    camPtr->rollStep = 0;
    camPtr->rollFrames = 0;
    camPtr->camAnimTime = 0;
    camPtr->camAnim = 0;
    camPtr->camAnimLoop = 0;
    camPtr->shakeForever = 0;
    camPtr->modeFrames = 0;
}

void GameCamera_DtorStub(void *arg0)
{
}

static inline void PutAt(const GameCamera *cam, Pos3W *r)
{
    r->x = cam->target.x;
    r->y = cam->target.y;
    r->z = cam->target.z;
}

static inline void SetEye(GameCamera *cam, Pos3W &t, const Vec3W *v)
{
    if (v)
        t = *(const Pos3W *)v;
    *(Pos3W *)&cam->eye = t;
}

static inline void SetAt(GameCamera *cam, Pos3W &t, const Vec3W *v)
{
    if (v)
        t = *(const Pos3W *)v;
    *(Pos3W *)&cam->target = t;
}

extern "C" {
void GameCamera_Update(GameCamera *cam)
{
    using namespace vec_ops;
    int updated = 0;
    Pos3W t, u;
    Pos3W *pt = &t, *pu = &u;
    switch (cam->mode) {
    case CAMERA_MODE_FOLLOW:
    case CAMERA_MODE_FOLLOW_NO_TURNING:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateFollow(cam);
        break;
    case CAMERA_MODE_BATTLE:
        GameCamera_UpdateBattle(cam);
        updated = 1;
        break;
    case CAMERA_MODE_FIXED:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateFixed(cam);
        break;
    case CAMERA_MODE_MOVE:
        if (g_GameState.pauseMode)
            break;
        GameCamera_UpdateMove(cam);
        updated = 1;
    case CAMERA_MODE_STILL:
        break;
    case CAMERA_MODE_PATH:
    case CAMERA_MODE_PATH_OFFSET:
        GameCamera_UpdateOnPath(cam);
        break;
    case CAMERA_MODE_SHOT:
        GameCamera_UpdateShot(cam);
        updated = 1;
        break;
    case CAMERA_MODE_ORBIT:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateOrbit(cam);
        break;
    case CAMERA_MODE_KEY_MOVE:
        GameCamera_UpdateKeyMove((CamN *)cam);
        break;
    case CAMERA_MODE_ANIM: {
        if (cam->camAnim && !cam->camAnimPaused) {
            cam->camAnimTime += cam->moveScale;
            CamAnim_Apply((void *)AS_POINTER(cam->camAnim), (char *)&cam->camera, &cam->camAnimTime,
                (char *)&cam->moveTarget, cam->moveYaw, cam->camAnimLoop);
        }
        SetEye(g_Camera, t, &cam->camera.eye);
        SetAt(g_Camera, t, &cam->camera.target);
        GameCamera_SetFov(g_Camera, cam->camera.fov);
        GameCamera_SetRoll(g_Camera, cam->camera.roll);
        break;
    }
    case CAMERA_MODE_FOLLOW_ON_PATH:
        GameCamera_UpdateFollow(cam);
        break;
    case CAMERA_MODE_BATTLE_KEY:
        GameCamera_UpdateBattleKey((GameCameraView *)cam);
        break;
    case CAMERA_MODE_VIEWPORT:
        GameCamera_ApplyViewport(cam, 0);
        break;
    }
    if (updated) {
        u.x = cam->eye.x;
        u.y = cam->eye.y;
        u.z = cam->eye.z;
        *(Pos3W *)&cam->shakeEye = u;
        PutAt(cam, &u);
        *(Pos3W *)&cam->shakeTarget = u;
    }
    GameCamera_UpdateShake(cam);
    GameCamera_StepRoll(cam);
    GameCamera_StepFov(cam);
    GameCamera_ApplyToCamera(cam);
    if (++cam->modeFrames >= 4)
        cam->flags &= ~CAMERA_MODE_JUST_SET;
}
}

void GameCamera_DrawStub(void)
{
}

int GameCamera_ReturnFalse(void)
{
    return 0;
}

void GameCamera_ApplyViewport(GameCamera *camera, int arg1)
{
    Camera_ApplyViewport(&camera->camera);
}

void GameCamera_BuildView(GameCamera *camera)
{
    Camera_BuildView(&camera->camera);
}

void GameCamera_BuildProjection(GameCamera *camera)
{
    Camera_BuildProjection(&camera->camera);
}

void GameCamera_SetFov(GameCamera *camera, float fov)
{
    camera->fov = fov;
    Camera_SetFov(&camera->camera, fov);
}

void GameCamera_SetFovNow(Addr camera, float fov)
{
    GameCamera_SetFov((GameCamera *)camera, fov);
    GameCamera_StepFov((GameCamera *)camera);
    Camera_BuildProjection((Camera *)(camera + 80));
}

float GameCamera_GetFov(GameCamera *camera)
{
    return camera->fov;
}

void GameCamera_StartFovStep(GameCamera *camera, int fovFrames, float fovStep)
{
    camera->fovStep = fovStep;
    camera->fovFrames = fovFrames;
    camera->flags = (camera->flags | CAMERA_DIRTY);
}

void GameCamera_SmoothYaw(GameCamera *motion)
{
    if (Event_IsActive() || !(g_GameState.flags & GAME_FIELD_ACTIVE))
        return;
    switch (motion->mode) {
    case CAMERA_MODE_FIXED:
    case CAMERA_MODE_STILL:
    case CAMERA_MODE_PATH:
    case CAMERA_MODE_PATH_OFFSET:
    case CAMERA_MODE_FOLLOW_NO_TURNING: {
        float target = Camera_GetYaw(&motion->camera);
        if (motion->flags & CAMERA_RESTART_SMOOTH_YAW) {
            motion->smoothYaw = motion->smoothYawGoal = Camera_GetYaw(&motion->camera);
            motion->flags &= ~CAMERA_RESTART_SMOOTH_YAW;
        }
        if (motion->smoothFrame < 30) {
            float current = motion->smoothYaw;
            float delta = Angle_AbsDiffRad(target, current);
            motion->smoothYaw = motion->smoothYawGoal = current + delta * 0.05f;
            if (++motion->smoothFrame == 30) {
                motion->smoothYaw = motion->smoothYawGoal = target;
            }
        } else {
            motion->smoothYaw = motion->smoothYawGoal = target;
        }
        break;
    }
    }
}

static inline void CopyXYZ(Vec3A *to, const Vec3A *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void GameCamera_Dolly(GameCamera *orbit, const Vec3A *direction, float distance)
{
    Vec3A position, offset, point, center;
    Vec3A pointStep, pointSum, centerStep, centerSum;
    Vfpu_Vec3Scale(&pointStep, direction, distance);
    CopyXYZ(&offset, &pointStep);
    Vec3A *offsetPtr = &offset;
    Vfpu_Vec3Add(&pointSum, ((Vec3A *)&orbit->eye), offsetPtr);
    CopyXYZ(&position, &pointSum);
    point = position;
    Vfpu_Vec3Scale(&centerStep, direction, distance);
    CopyXYZ(&offset, &centerStep);
    Vfpu_Vec3Add(&centerSum, ((Vec3A *)&orbit->target), &offset);
    CopyXYZ(&position, &centerSum);
    center = position;
    (*(Vec3A *)&orbit->eye) = point;
    (*(Vec3A *)&orbit->target) = center;
}

int GameCamera_TestModel(char *camera, void *actor)
{
    Vec4 pos;
    Mat4 mat;
    float scale;
    void *dst = camera + 0x50;
    Model_GetBoundSphere((Model *)actor, (Vec3 *)&pos, &scale);
    scale *= 0.1f;
    pos.x *= 0.1f;
    pos.y *= 0.1f;
    pos.z *= 0.1f;
    Model_GetBoneWorldMatrix((Model *)actor, 0, &mat);
    pos.x += mat.m[12];
    pos.y += mat.m[13];
    pos.z += mat.m[14];
    return Camera_TestSphere((Camera *)dst, &pos, scale);
}

void GameCamera_FaceTarget(GameCamera *controller)
{
    Actor *target = Actor_FindByKind(controller->actorKind);
    float degreesToRadians = 0.017453292f;
    if (target) {
        controller->angles.y = Actor_GetYaw(target) + 3.14159265f;
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        GameCamera_SetFov(g_Camera, g_CameraParams->dungeonFov * degreesToRadians);
    } else {
        GameCamera_SetFov(g_Camera, g_CameraParams->fieldFov * degreesToRadians);
    }
    controller->flags |= CAMERA_JUMP | CAMERA_DIRTY;
}

void GameCamera_OrbitX(GameCamera *orbit, float angle)
{
    GameCamera *orbitValue = orbit;
    Vec3WA offset, center, rotated;
    Vec3WA *out = &rotated;
    Vec3WA delta, point, sum;
    Vfpu_Vec3Sub(&delta, &orbitValue->eye, &orbitValue->target);
    offset.x = delta.x;
    Vec3WA *result = &sum;
    offset.y = delta.y;
    offset.z = delta.z;
    Vec3_RotateX((Vec3 *)out, (Vec3 *)&offset, angle);
    center.x = orbitValue->target.x;
    center.y = orbitValue->target.y;
    center.z = orbitValue->target.z;
    Vfpu_Vec3Add(result, out, &center);
    point.x = sum.x;
    point.y = sum.y;
    point.z = sum.z;
    rotated = point;
    orbitValue->eye = rotated;
}

void GameCamera_OrbitY(GameCamera *orbit, float angle)
{
    GameCamera *orbitValue = orbit;
    Vec3WA offset, center, rotated;
    Vec3WA *out = &rotated;
    Vec3WA delta, point, sum;
    Vfpu_Vec3Sub(&delta, &orbitValue->eye, &orbitValue->target);
    offset.x = delta.x;
    Vec3WA *result = &sum;
    offset.y = delta.y;
    offset.z = delta.z;
    Vec3_RotateY((Vec3 *)out, (Vec3 *)&offset, angle);
    center.x = orbitValue->target.x;
    center.y = orbitValue->target.y;
    center.z = orbitValue->target.z;
    Vfpu_Vec3Add(result, out, &center);
    point.x = sum.x;
    point.y = sum.y;
    point.z = sum.z;
    rotated = point;
    orbitValue->eye = rotated;
}

inline void Div(Pos3W &o, const Pos3W &a, float k)
{
    using namespace vec_ops;
    Pos3W r;
    Vfpu_Vec3Scale(&r, &a, 1.0f / k);
    Copy(o, r);
}

inline void DivD(Pos3W &o, const Pos3W &a, float k)
{
    using namespace vec_ops;
    Pos3W r;
    float i = 1.0f / k;
    Vfpu_Vec3Scale(&r, &a, i);
    Copy(o, r);
}

inline void Ease0(Pos3W &t, const Pos3W &a, const Pos3W &b, GameCamera *camera, int n)
{
    using namespace vec_ops;
    Pos3W s, m, d;
    Sub(d, b, a);
    const Pos3W *qm = &d;
    Scale(m, *qm, (float)(camera->moveFrame));
    const Pos3W *q = &m;
    DivD(s, *q, (float)n);
    Add(t, a, s);
}

inline void Ease1(Pos3W &t, const Pos3W &a, const Pos3W &b, GameCamera *camera, int n)
{
    using namespace vec_ops;
    Pos3W s, m, d;
    Sub(d, b, a);
    const Pos3W *qm = &d;
    Scale(m, *qm, (float)((n * 2 - camera->moveFrame + 1) * camera->moveFrame / 2));
    const Pos3W *q = &m;
    Div(s, *q, (float)((n + 1) * n / 2));
    Add(t, a, s);
}

inline void Ease2(Pos3W &t, const Pos3W &a, const Pos3W &b, GameCamera *camera, int n)
{
    using namespace vec_ops;
    Pos3W s, m, d;
    Sub(d, b, a);
    const Pos3W *qm = &d;
    Scale(m, *qm, (float)((camera->moveFrame - 1) * camera->moveFrame / 2));
    const Pos3W *q = &m;
    Div(s, *q, (float)((n - 1) * n / 2));
    Add(t, a, s);
}

int GameCamera_EvalMove(GameCamera *camera, int mode, int n, Pos3W *eye, Pos3W *at)
{
    using namespace vec_ops;
    int c = n;
    int done = 0;
    Pos3W u, t;
    Pos3W *pu = &u, *pt = &t;
    if (c < camera->moveFrame)
        return 1;
    switch (mode) {
    case CAMERA_EASE_LINEAR:
        Ease0(t, *(const Pos3W *)&camera->moveFromEye, *(const Pos3W *)&camera->moveToEye, camera, c);
        *eye = t;
        Ease0(t, *(const Pos3W *)&camera->moveFromTarget, *(const Pos3W *)&camera->moveToTarget, camera, c);
        *at = t;
        break;
    case CAMERA_EASE_OUT:
        Ease1(t, *(const Pos3W *)&camera->moveFromEye, *(const Pos3W *)&camera->moveToEye, camera, c);
        *eye = t;
        Ease1(t, *(const Pos3W *)&camera->moveFromTarget, *(const Pos3W *)&camera->moveToTarget, camera, c);
        *at = t;
        break;
    case CAMERA_EASE_IN:
        Ease2(t, *(const Pos3W *)&camera->moveFromEye, *(const Pos3W *)&camera->moveToEye, camera, c);
        *eye = t;
        Ease2(t, *(const Pos3W *)&camera->moveFromTarget, *(const Pos3W *)&camera->moveToTarget, camera, c);
        *at = t;
        break;
    }
    if (camera->moveFrame >= c) {
        *eye = *(const Pos3W *)&camera->moveToEye;
        *at = *(const Pos3W *)&camera->moveToTarget;
        done = 1;
    }
    camera->moveFrame++;
    return done;
}

void GameCamera_ClearMove(GameCamera *camera)
{
    camera->moveDone = 0;
    camera->moveFrame = 0;
}

unsigned char GameCamera_IsMoveDone(GameCamera *camera)
{
    return camera->moveDone;
}

void GameCamera_SetBattleMode(GameCamera *camera, int mode)
{
    if (camera->battleMode != mode) {
        camera->prevBattleMode = camera->battleMode;
        camera->battleMode = mode;
        switch (camera->battleMode) {
        case CAMERA_BATTLE_RESET:
            break;
        case CAMERA_BATTLE_HELD:
            break;
        case CAMERA_BATTLE_JUMP:
            break;
        case CAMERA_BATTLE_SMOOTH:
            break;
        case CAMERA_BATTLE_DIRECT:
            break;
        }
    }
}

static inline int ClampMode(const int &value, const int &low, const int &high)
{
    int result;
    if (value < low)
        result = low;
    else if (value > high)
        result = high;
    else
        result = value;
    return result;
}

int GameCamera_SetViewMode(GameCamera *view, int mode, unsigned char force)
{
    if (view->viewMode == mode && !force)
        return 0;
    int result = 1;
    view->viewMode = ClampMode(mode, 1, 2);
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    BattleCameraData *settings = battle->camera;
    switch (view->viewMode) {
    case 1:
        view->aroundAngle = settings->viewAngle1;
        view->viewSide = 1;
        break;
    case 2:
        view->aroundAngle = settings->viewAngle2;
        view->viewSide = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

void GameCamera_StartShot(GameCamera *camera, int id)
{
    Battle *battle;
    if (id >= 0 && id < 0x642) {
        unsigned int flags = camera->flags;
        BattleCameraShot local;
        camera->shotId = id;
        camera->flags = flags | CAMERA_DIRTY;
        camera->shotFrame = 0;
        battle = Battle_Get();
        if (battle) {
            local = battle->camera->shots[id];
            GameCamera_SetShotSide(camera, local.side);
            GameCamera_UpdateShot(camera);
        }
    }
}

// The match depends on Pos3 at position.
struct Fighter {
    char pad00[4];
    REF(Fighter) opponent;
    char pad08[0x28];
    Pos3 position;
};

void GameCamera_SetShotSide(GameCamera *view, int side)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    Fighter *fighter = (Fighter *)battle->shotUnit;
    Fighter *opponent = fighter->opponent;
    Pos3 first(fighter->position);
    Pos3 second(opponent->position);
    Pos3 forward, backward, delta, reverse;
    switch (side) {
    case 0:
        Vfpu_Vec3Sub(&delta, &first, &second);
        forward.x = delta.x;
        forward.y = delta.y;
        forward.z = delta.z;
        (*(Pos3 *)&view->shotForward) = forward;
        break;
    case 1:
        Vfpu_Vec3Sub(&reverse, &second, &first);
        backward.x = reverse.x;
        backward.y = reverse.y;
        backward.z = reverse.z;
        (*(Pos3 *)&view->shotForward) = backward;
        break;
    }
}

inline void PlaceAroundCopy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void PlaceAroundScale(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, q, k);
    PlaceAroundCopy(o, r);
}

inline void PlaceAroundAdd(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Add(&r, &a, &b);
    PlaceAroundCopy(o, r);
}

inline void PlaceAroundSub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Sub(&r, q, &b);
    PlaceAroundCopy(o, r);
}

inline void AddTo(Vec3WA &h, const Vec3WA &b)
{
    Vec3WA t;
    PlaceAroundAdd(t, h, b);
    h = t;
}

void GameCamera_PlaceAround(
    Camera *camera, Vec3WA *out, const Vec3WA *at, const Vec3WA *dir, float distance, float pitch, float yaw, float fov)
{
    Vec3WA a, d, e, f;
    Vec3WA forward, g, h;
    forward.x = 0;
    forward.y = 0;
    forward.z = 1.0f;
    PlaceAroundScale(a, forward, distance);
    PlaceAroundAdd(g, *at, a);
    const Vec3WA &gr = g;
    Vec3WA *w = &h;
    PlaceAroundSub(d, gr, *at);
    Vec3_RotateX((Vec3 *)w, (Vec3 *)&d, pitch * 0.0174532924f);
    AddTo(h, *at);
    w = &f;
    Vec3_NormalizeXZ((const Vec3 *)dir, (Vec3 *)&a);
    Vec3_RotateY((Vec3 *)w, (Vec3 *)&a, yaw * 0.0174532924f);
    PlaceAroundScale(d, *w, distance);
    PlaceAroundAdd(e, *at, d);
    *out = e;
    out->y = h.y;
    GameCamera_SetFov((GameCamera *)camera, fov * 0.0174532924f);
}

void GameCamera_StartKeyMove1(Addr camera, int arg1)
{
    GameCamera_StartKeyMove((CamN *)camera, 1);
}

void GameCamera_StartKeyMove0(Addr camera, int arg1)
{
    GameCamera_StartKeyMove((CamN *)camera, 0);
}

struct GameCameraView : GameCamera {
    void PutAt(Vec3WA *r) const
    {
        r->x = target.x;
        r->y = target.y;
        r->z = target.z;
    }
};

inline BattleUnit *Pick(REF(BattleUnit) * units, int index)
{
    if (index < 0 || index >= 4)
        return 0;
    return units[index];
}

struct UnitList {
    REF(BattleUnit) list[4];

    BattleUnit *Get(const int &i) { return Pick(list, i); }
};

inline float Max(const float &value, const float &minValue)
{
    return value < minValue ? minValue : value;
}

inline void Calc(GameCameraView *camera, Vec3WA *eye, Vec3WA *at, const BattleCameraKey &key)
{
    using namespace vec_ops;
    GameCamera_GetUnitPoint(camera, key.unit, key.part, (Vec3A *)at, 0.0f, 0.0f, 0.0f);
    at->y = Max(at->y, 0.0f);
    float dist = key.dist, pitch = key.pitch, yaw = key.yaw, fov = key.fov;
    GameCamera_PlaceAround((Camera *)camera, eye, at, ((Vec3WA *)&camera->shotForward), dist, pitch, yaw, fov);
    if (key.offsetX != 0.0f || key.offsetY != 0.0f || key.offsetZ != 0.0f)
        GameCamera_GetUnitPoint(camera, key.unit, key.part, (Vec3A *)at, key.offsetX, key.offsetY, key.offsetZ);
}

void GameCamera_StartKeyShot(GameCameraView *view, int kind)
{
    using namespace vec_ops;
    Addr battle = (Addr)Battle_Get();
    if (!battle)
        return;
    Vec3WA t;
    int unitIndex;
    BattleCameraKey key;
    if (kind == CHARA_SABER)
        key = ((Battle *)battle)->camera->keys[0];
    else if (kind == CHARA_ARCHER)
        key = ((Battle *)battle)->camera->keys[2];
    else if (kind == CHARA_CASTER)
        key = ((Battle *)battle)->camera->keys[1];
    else
        key = ((Battle *)battle)->camera->keys[0];
    Vec3WA eye, at;
    unitIndex = key.unit;
    GameCamera_SetMode(view, CAMERA_MODE_STILL, 0);
    BattleUnit *unit = ((UnitList *)((Battle *)battle)->units)->Get(unitIndex);
    if (!unit)
        return;
    Copy(t, view->eye);
    eye = t;
    view->PutAt(&t);
    at = t;
    BattleUnit_GetForward(unit, (Vec3 *)&t);
    (*(Vec3WA *)&view->shotForward) = t;
    Calc(view, &eye, &at, key);
    view->eye = eye;
    view->target = at;
    GameCamera_SetRoll(view, key.cameraRoll);
}

void GameCamera_SetShotBlend(GameCamera *camera, int index, float blendRates, int blendShots)
{
    if (index < 0 || (unsigned int)index >= 8)
        return;
    if (blendRates < 0.0f)
        blendRates = 0.0f;
    else if (!(blendRates <= 1.0f))
        blendRates = 1.0f;
    camera->blendShots[index] = blendShots;
    camera->blendRates[index] = blendRates;
}

void GameCamera_ClearShotBlends(void *arg0)
{
    unsigned int j;
    unsigned int i = 0;
    int none = -1;
    GameCamera *camB = (GameCamera *)arg0;
    do {
        camB->blendShots[0] = none;
        i += 1;
        camB = (GameCamera *)((char *)camB + 4);
    } while (i < 8U);
    j = 0;
    do {
        ((GameCamera *)arg0)->blendRates[0] = 0.25f;
        j += 1;
        arg0 = (char *)arg0 + 4;
    } while (j < 8U);
}

void GameCamera_StartShakeEx(
    GameCamera *camera, int mode, int duration, float first, float second, float c, float d, float e, float f)
{
    GameCamera_StartShake(camera, mode, duration, first, second);
    camera->f514 = e;
    camera->f518 = f;
    camera->f51C = c;
    camera->f520 = d;
    camera->flags |= CAMERA_DIRTY;
}

void GameCamera_HaltShake(GameCamera *camera)
{
    if (camera->shakeFrame != -1 && camera->shakeMode != CAMERA_SHAKE_RANDOM_NO_RETURN) {
        camera->eye = camera->shakeEye;
        camera->target = camera->shakeTarget;
    }
    unsigned int flags = camera->flags;
    camera->shakeFrame = -1;
    camera->shakeFrames = -1;
    ((volatile GameCamera *)camera)->shakeForever = 0;
    camera->flags = flags | CAMERA_DIRTY;
}

unsigned int GameCamera_IsShaking(GameCamera *camera)
{
    if (((camera->shakeFrames < camera->shakeFrame) && (camera->shakeForever == '\0')) ||
        ((camera->shakeFrame == -1 && (camera->shakeForever == '\0')))) {
        return 0;
    }
    return 1;
}

void GameCamera_StartOrbit(GameCamera *camera, int orbitXFrames, float orbitXStep, int orbitYFrames, float orbitYStep,
    int dollyFrames, float dollyStep)
{
    camera->orbitXFrames = orbitXFrames;
    camera->orbitYFrames = orbitYFrames;
    camera->orbitXStep = orbitXStep;
    camera->orbitYStep = orbitYStep;
    camera->dollyFrames = dollyFrames;
    camera->dollyStep = dollyStep;
    camera->flags |= CAMERA_DIRTY;
}

int GameCamera_IsOrbiting(GameCamera *camera)
{
    if ((camera->orbitXFrames != 0) || (camera->orbitYFrames != 0) || (camera->dollyFrames != 0)) {
        return 1;
    }
    return 0;
}

void GameCamera_ApplyToCamera(GameCamera *camera)
{
    Camera_SetEye(&camera->camera, (const Vec3W *)&camera->eye);
    Camera_SetTarget(&camera->camera, (const Vec3W *)&camera->target);
    Camera_GetProjection(&camera->camera);
    Camera_GetView(&camera->camera);
}

float GameCamera_GetYaw(GameCamera *camera)
{
    return Camera_GetYaw(&camera->camera);
}

Mat4 *GameCamera_GetInverseRotation(GameCamera *camera)
{
    return Camera_GetInverseRotation(&camera->camera);
}

void GameCamera_SetRoll(GameCamera *camera, float roll)
{
    camera->camera.roll = roll;
    camera->roll = roll;
    camera->camera.dirty = (camera->camera.dirty | 2);
}

void GameCamera_SetRollNow(Addr camera, float arg1)
{
    GameCamera_SetRoll((GameCamera *)camera, arg1);
    GameCamera_StepRoll((GameCamera *)camera);
    GameCamera_BuildView((GameCamera *)camera);
}

float GameCamera_GetRoll(GameCamera *camera)
{
    return camera->roll;
}

void GameCamera_StartRollStep(GameCamera *camera, int rollFrames, float rollStep)
{
    camera->rollStep = rollStep;
    camera->rollFrames = rollFrames;
    camera->flags = (camera->flags | CAMERA_DIRTY);
}

struct B {
    char pad[0x44];
    VTABLE
    VIRTUAL_DTOR(B);
    VIRTUAL(2, void, f1, (), (void *), (self));
};

struct C : B {
    unsigned flags;
};

int GameCamera_UpdateIfDirty(void *camera)
{
    if (((C *)camera)->flags & CAMERA_DIRTY) {
        ((C *)camera)->f1();
        ((C *)camera)->flags &= ~CAMERA_DIRTY;
        return 1;
    }
    return 0;
}

void GameCamera_SetNear(GameCamera *camera, float zNear)
{
    Camera_SetNear(&camera->camera, zNear);
}

void GameCamera_SetFar(GameCamera *camera, float zFar)
{
    Camera_SetFar(&camera->camera, zFar);
}

float GameCamera_GetNear(GameCamera *camera)
{
    return Camera_GetNear(&camera->camera);
}

float GameCamera_GetFar(GameCamera *camera)
{
    return Camera_GetFar(&camera->camera);
}

void GameCamera_ApplyView(GameCamera *camera)
{
    Camera_ApplyView(((char *)&camera->camera));
}

void GameCamera_ApplyProjection(GameCamera *camera)
{
    Camera_ApplyProjection(((char *)&camera->camera));
}

void GameCamera_UpdateFixed(GameCamera *camera)
{
    Vec3W pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    GameCamera *actor = (GameCamera *)Actor_FindByKind(camera->actorKind);
    if (actor) {
        Vec3W *base = (Vec3W *)Actor_BackupPos((Actor *)actor);
        Vec3W copy, sum;
        pos.x = base->x;
        pos.y = base->y;
        pos.z = base->z;
        Vfpu_Vec3Add(&sum, &pos, &camera->eyeOffset);
        copy.x = sum.x;
        copy.y = sum.y;
        copy.z = sum.z;
        pos = copy;
        GameCamera_ClampYaw(camera, (Vec3WA *)&pos);
        (*(Vec3W *)&camera->target) = pos;
    }
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    using namespace vec_ops_a;
    const Vec3WA *q = &a;
    Vec3A r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

void GameCamera_UpdateOnPath(GameCamera *camera)
{
    using namespace vec_ops_a;
    Vec3WA p, d, seg[2], c, eye, at, pos;
    int pointCount;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Vec3WA *pp = &pos;
    Actor *actor = Actor_FindByKind(camera->actorKind);
    if (!actor)
        return;
    Actor_GetPos(actor, &p);
    const Vec3 *q = (const Vec3 *)Field_GetPoint(camera->pathId, (Addr)&pointCount);
    if (!q)
        return;
    float bestDist = 999999.9f;
    int n = 0;
    Vec3WA n1, dv, n2, n3;
    Vec3WA *p1 = &n1, *pn = &n2, *pm = &n3;
    for (int i = 0; i < pointCount; i++, q++) {
        seg[n].x = q->x;
        seg[n].y = q->y;
        seg[n].z = q->z;
        n++;
        if (n == 2) {
            if (Segment_ClosestPoint(&c, &seg[0], &seg[1], &p)) {
                Sub(n1, c, p);
                dv = n1;
                float len = Length(dv);
                if (len < bestDist) {
                    bestDist = len;
                    pos = c;
                }
            }
            seg[0] = seg[1];
            n = 1;
        }
    }
    if (camera->mode == CAMERA_MODE_PATH_OFFSET) {
        Add(n2, pos, (*(Vec3WA *)&camera->eyeOffset));
        eye = n2;
        Add(n2, p, camera->pathTargetOffset);
        at = n2;
        GameCamera_ClampYaw(camera, &at);
    } else {
        Vec3WA dir;
        Sub(n3, camera->pathTargetOffset, camera->pathEyeBase);
        d = n3;
        float len = Length(d);
        Normalize(dir, d);
        Mul(n3, dir, -len);
        d = n3;
        pos += (*(Vec3WA *)&camera->eyeOffset);
        Add(n3, pos, d);
        eye = n3;
        at = pos;
    }
    camera->eye = eye;
    camera->target = at;
}

struct ClampYawMat {
    Vec4A r[4];
};

inline float WL(float a)
{
    if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

inline float Wrap(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else
        a = WL(a);
    return a;
}

inline void Apply(Vec3WA &v, ClampYawMat &m)
{
    using namespace vec_ops;
    Vec4A r, q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, &m, &q);
    if (r.w != 0.0f) {
        v.x = r.x / r.w;
        v.y = r.y / r.w;
        v.z = r.z / r.w;
    } else {
        v.x = r.x;
        v.y = r.y;
        v.z = r.z;
    }
}

void GameCamera_ClampYaw(GameCamera *camera, Vec3WA *out)
{
    using namespace vec_ops;
    float minDeg = camera->yawMin, maxDeg = camera->yawMax;
    if (minDeg == 0.0f && 360.0f == maxDeg)
        return;
    Vec3WA t, n;
    ClampYawMat m;
    Vec3WA fwd, d;
    Vec3WA *pt = &t;
    fwd.y = fwd.x = 0.0f;
    fwd.z = 1.0f;
    float minRad = 0.017453292f * minDeg;
    float maxRad = maxDeg * 0.017453292f;
    pt = &fwd;
    Sub(t, *out, camera->eye);
    d = t;
    float dist = Length(d);
    Normalize(t, d);
    d = t;
    float pitch = Vec3_GetPitch((Vec3 *)&d);
    float a_ry = Vec3_GetYaw((Vec3 *)&d);
    if (a_ry < 0.0f)
        a_ry = D_089B0358 - fabs(a_ry);
    if (a_ry >= maxRad)
        a_ry = maxRad;
    else if (minRad > a_ry)
        a_ry = minRad;
    a_ry = Wrap(a_ry);
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotX(&m, &m, pitch);
    sceVfpuMatrix4RotY(&m, &m, a_ry);
    Apply(fwd, m);
    Scale(n, *pt, dist);
    Add(t, camera->eye, n);
    *out = t;
}

void GameCamera_UpdateMove(GameCamera *view)
{
    Vec3WA temp, point, center;
    float xValue;
    temp.x = xValue = view->eye.x;
    temp.y = view->eye.y;
    temp.z = view->eye.z;
    GameCamera *viewValue = view;
    point = temp;
    temp.x = viewValue->target.x;
    GameCamera *view2 = view;
    temp.y = view2->target.y;
    temp.z = view2->target.z;
    center = temp;
    view->moveDone = GameCamera_EvalMove(view, view->moveEase, view->moveFrames, (Pos3W *)&point, (Pos3W *)&center);
    view2->eye = point;
    view2->target = center;
}

template <class T> inline T Max(const T &a, const T &b)
{
    return a < b ? b : a;
}

inline void UpdateOrbitCopy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void UpdateOrbitSub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, &a, &b);
    UpdateOrbitCopy(o, r);
}

inline void UpdateOrbitAdd(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *q = &b;
    Vec3WA r;
    Vfpu_Vec3Add(&r, &a, q);
    UpdateOrbitCopy(o, r);
}

inline void UpdateOrbitNormalize(Vec3WA &o, const Vec3WA &a)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, q);
    UpdateOrbitCopy(o, r);
}

inline void UpdateOrbitScale(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, q, k);
    UpdateOrbitCopy(o, r);
}

void GameCamera_UpdateOrbit(GameCamera *camera)
{
    if (camera->orbitXFrames == -1 || camera->orbitXFrames > 0) {
        GameCamera_OrbitX(camera, camera->orbitXStep * 0.017453292f);
        if (camera->orbitXFrames > 0) {
            camera->orbitXFrames--;
            camera->orbitXFrames = Max<int>(camera->orbitXFrames, 0);
        }
    }
    if (camera->orbitYFrames == -1 || camera->orbitYFrames > 0) {
        GameCamera_OrbitY(camera, camera->orbitYStep * 0.017453292f);
        if (camera->orbitYFrames > 0) {
            camera->orbitYFrames--;
            camera->orbitYFrames = Max<int>(camera->orbitYFrames, 0);
        }
    }
    if (camera->dollyFrames > 0) {
        Vec3WA at, off, dir, diff, pos;
        camera->dollyFrames--;
        UpdateOrbitCopy(at, camera->eye);
        UpdateOrbitSub(diff, camera->eye, camera->target);
        UpdateOrbitNormalize(dir, diff);
        UpdateOrbitScale(off, dir, camera->dollyStep);
        Vec3WA *pp = &pos;
        UpdateOrbitAdd(pos, at, off);
        camera->eye = pos;
    }
}

struct UpdateBattleKeyUnitList {
    REF(BattleUnit) list[4];

    BattleUnit *Get(int i) { return Pick(list, i); }
};

inline void Nrm(Vec3WA &o, const Vec3WA &a)
{
    using namespace vec_ops;
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, q);
    Copy(o, r);
}

void GameCamera_UpdateBattleKey(GameCameraView *view)
{
    using namespace vec_ops;
    Addr battle = (Addr)Battle_Get();
    if (!battle)
        return;
    Vec3WA t;
    Vec3WA unused;
    Vec3WA eye, at;
    BattleCameraKey key;
    Vec3WA n, n2, n3;
    Vec3WA up, dir, rot;
    Vec3WA *pu = &unused;
    Copy(t, view->eye);
    eye = t;
    view->PutAt(&t);
    at = t;
    key = ((Battle *)battle)->camera->battleKey;
    int unitIndex = key.unit;
    BattleUnit *unit = ((UpdateBattleKeyUnitList *)((Battle *)battle)->units)->Get(unitIndex);
    if (!unit)
        return;
    BattleUnit_GetForward(unit, (Vec3 *)&t);
    (*(Vec3WA *)&view->shotForward) = t;
    Calc(view, &eye, &at, key);
    Vec3WA *pw = &up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Vec3WA *pd = &dir;
    Sub(n, eye, at);
    Nrm(dir, n);
    Sub(n2, eye, at);
    Vec3WA *pn2 = &n2;
    float len = Length(n2);
    Vec3_RotateAxis((Vec3W *)&rot, (Vec3W *)&dir, (Vec3W *)&up, key.cameraRoll * view->shotFrame * 0.017453292f);
    Scale(n2, rot, len);
    Vec3WA *p3 = &n3;
    Add(n3, at, n2);
    eye = n3;
    view->eye = eye;
    view->target = at;
    view->shotFrame += 1;
}

void GameCamera_AddShotOffset(GameCamera *camera, int target, Vec3W *out, float x, float y, float z)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    BattleUnit *first = battle->shotUnit;
    BattleUnit *second = first->foe;
    BattleUnit *left = first->master ? first->master : first->servant;
    BattleUnit *right = second->master ? second->master : second->servant;
    int firstId = first->side;
    int secondId = second->side;
    int leftValue = -1;
    if (left)
        leftValue = left->side;
    unsigned int leftId = leftValue;
    int rightValue = -1;
    if (right)
        rightValue = right->side;
    unsigned int rightId = rightValue;

    switch (target) {
    case 0:
        GameCamera_GetUnitPoint(camera, firstId, CAMERA_POINT_POSITION, (Vec3A *)out, x, y, z);
        break;
    case 1:
        GameCamera_GetUnitPoint(camera, firstId, CAMERA_POINT_HEAD, (Vec3A *)out, x, y, z);
        break;
    case 2:
        GameCamera_GetUnitPoint(camera, firstId, CAMERA_POINT_ROOT_BONE, (Vec3A *)out, x, y, z);
        break;
    case 3:
        GameCamera_GetUnitPoint(camera, secondId, CAMERA_POINT_POSITION, (Vec3A *)out, x, y, z);
        break;
    case 4:
        GameCamera_GetUnitPoint(camera, secondId, CAMERA_POINT_HEAD, (Vec3A *)out, x, y, z);
        break;
    case 5:
        GameCamera_GetUnitPoint(camera, secondId, CAMERA_POINT_ROOT_BONE, (Vec3A *)out, x, y, z);
        break;
    case 6:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(camera, leftId, CAMERA_POINT_POSITION, (Vec3A *)out, x, y, z);
        break;
    case 7:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(camera, leftId, CAMERA_POINT_HEAD, (Vec3A *)out, x, y, z);
        break;
    case 8:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(camera, leftId, CAMERA_POINT_ROOT_BONE, (Vec3A *)out, x, y, z);
        break;
    case 9:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(camera, rightId, CAMERA_POINT_POSITION, (Vec3A *)out, x, y, z);
        break;
    case 10:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(camera, rightId, CAMERA_POINT_HEAD, (Vec3A *)out, x, y, z);
        break;
    case 11:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(camera, rightId, CAMERA_POINT_ROOT_BONE, (Vec3A *)out, x, y, z);
        break;
    }
}

inline float Mirror(int k, float v)
{
    float r = v;
    if (k == 1 || k == 3)
        r = -v;
    return r;
}

inline float Flip(int k, float v)
{
    if (k == 1 || k == 3)
        return -v;
    return v;
}

bool GameCamera_PlaceForShot(GameCamera *camera, Pos3W *eye, Vec3W *target, BattleCameraShot shot)
{
    Battle *battle = Battle_Get();
    if (battle == 0)
        return false;
    GameCamera_AddShotOffset(camera, shot.part, target, 0.0f, 0.0f, 0.0f);
    target->y = Max(target->y, 0.0f);
    int kind = battle->shotUnit->side;
    float z = shot.dist, x = shot.pitch, y = Mirror(kind, shot.yaw), w = shot.fov;
    GameCamera_PlaceAround(
        (Camera *)camera, (Vec3WA *)eye, (const Vec3WA *)target, (const Vec3WA *)&camera->shotForward, z, x, y, w);
    if (shot.offsetX != 0.0f || shot.offsetY != 0.0f || shot.offsetZ != 0.0f)
        GameCamera_AddShotOffset(camera, shot.part, target, Flip(kind, shot.offsetX), shot.offsetY, shot.offsetZ);
    return true;
}

void GameCamera_SetMode(GameCamera *camera, int mode, bool force)
{
    camera->smoothFrame = 0;
    if (mode == camera->mode && !force)
        return;
    camera->prevMode = camera->mode;
    camera->mode = mode;
    camera->modeFrames = 0;
    camera->flags |= CAMERA_MODE_JUST_SET;
    camera->flags &= ~CAMERA_TURNED_BY_PLAYER;
    if (!camera->shakeForever)
        GameCamera_HaltShake(camera);
    else {
        Vec3WA t;
        Vec3WA *pt = &t;
        t.x = camera->eye.x;
        t.y = camera->eye.y;
        t.z = camera->eye.z;
        camera->shakeEye = t;
        pt->x = camera->target.x;
        pt->y = camera->target.y;
        t.z = camera->target.z;
        camera->shakeTarget = t;
    }
    camera->camAnim = 0;
    camera->flags |= CAMERA_DIRTY;
    switch (camera->mode) {
    case CAMERA_MODE_NONE:
        break;
    case CAMERA_MODE_FOLLOW_ON_PATH:
        camera->pathId = 0;
    case CAMERA_MODE_FOLLOW: {
        Actor *actor = Actor_FindByKind(camera->actorKind);
        if (actor)
            camera->angles.y = Actor_GetYaw(actor) + 3.1415927f;
        // Also clears the two flags set above.
        camera->flags = CAMERA_JUMP;
        break;
    }
    case CAMERA_MODE_FOLLOW_NO_TURNING:
        // Also clears the two flags set above.
        camera->flags = CAMERA_JUMP;
        break;
    case CAMERA_MODE_PATH:
    case CAMERA_MODE_PATH_OFFSET:
        camera->pathId = 0;
        break;
    case CAMERA_MODE_BATTLE:
        if (camera->prevMode != CAMERA_MODE_SHOT) {
            GameCamera_SetBattleMode(camera, CAMERA_BATTLE_RESET);
        }
        camera->shotPriority = -1;
        camera->viewKind = CAMERA_VIEW_NORMAL;
        break;
    case CAMERA_MODE_SHOT:
    case CAMERA_MODE_KEY_MOVE:
    case CAMERA_MODE_BATTLE_KEY:
        camera->shotFrame = 0;
        if (camera->mode == CAMERA_MODE_KEY_MOVE) {
            int nextShot = -1;
            Battle *battle = Battle_Get();
            if (battle)
                nextShot = Battle_TakeNextShot(battle);
            if (nextShot != -1)
                camera->lastRandomShot = nextShot;
            else {
                Rng g;
                int randomShot;
                do {
                    randomShot = g.Next() % 3;
                    if (randomShot != camera->lastRandomShot) {
                        camera->lastRandomShot = randomShot;
                        break;
                    }
                } while (1);
            }
        }
        break;
    }
}

static inline void PutPos(const BattleUnit *unit, Vec3A *r)
{
    r->x = unit->position.x;
    r->y = unit->position.y;
    r->z = unit->position.z;
}

struct Rows {
    float m[12];
    float px, py, pz, pw;
} __attribute__((aligned(16)));

union Mat {
    Mat4 i;
    Rows r;
};

inline void SetV(Vec3A &o, Vec3A &t, float x, float y, float z)
{
    using namespace vec_ops;
    t.x = x;
    t.y = y;
    t.z = z;
    o = t;
}

FORCE_INLINE void GetHeadMatrix(BattleUnit *unit, Mat *matrix)
{
    if (Chara_GetKind(unit->actor) != 2)
        Model_GetWorldMatrixById(&unit->actor->model, 4, matrix);
    else
        Model_GetWorldMatrixById(&unit->actor->model, 0x385, matrix);
}

FORCE_INLINE void RaiseForKind(BattleUnit *unit, Vec3A *out)
{
    if (unit->kind == 0x57 || unit->kind == 0x58 || unit->kind == 0x59 || unit->kind == 0x5A || unit->kind == 0x5B)
        out->y += 1.0f;
    if (unit->kind == 0x7F || unit->kind == 0x80 || unit->kind == 0x81 || unit->kind == 0x82 || unit->kind == 0x83)
        out->y += 0.5f;
}

void GameCamera_GetUnitPoint(GameCamera *camera, int who, int kind, Vec3A *out, float x, float y, float z)
{
    using namespace vec_ops;
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    BattleUnit *unit = Pick(battle->units, who);
    if (!unit)
        return;
    Vec3A forward, n;
    Mat m;
    Vec3A t, s;
    Vec3A bside;
    BattleUnit_GetForward(unit, (Vec3 *)&forward);
    Normalize(n, forward);
    m.i = g_IdentityMatrix;
    Vec3A *pn = &n;
    out->x = out->y = out->z = 0.0f;
    Vec3A *pt;
    switch (kind) {
    case CAMERA_POINT_POSITION: {
        pt = &t;
        PutPos(unit, &t);
        *out = t;
    } break;
    case CAMERA_POINT_HEAD: {
        pt = &t;
        GetHeadMatrix(unit, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        RaiseForKind(unit, out);
    } break;
    case CAMERA_POINT_ROOT_BONE: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_BATTLE_AXIS: {
        pt = &t;
        {
            Battle_GetAxis(battle, (Pos3W *)pt, (Pos3W *)out);
            n = t;
        }
    } break;
    case CAMERA_POINT_BONE_CD: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xcd, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_BONE_CE: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xce, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_BONE_CF: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xcf, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_BONE_D0: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd0, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_BONE_D1: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd1, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_BONE_D2: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd2, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_BONE_D3: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd3, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case CAMERA_POINT_HEAD_NO_DEPTH: {
        pt = &t;
        if (Chara_GetKind(unit->actor) != 2)
            Model_GetWorldMatrixById(&unit->actor->model, 4, &m);
        else
            Model_GetWorldMatrixById(&unit->actor->model, 0x385, &m);
        SetV(*out, t, m.r.px, m.r.py, 0.0f);
    } break;
    }
    if (x == 0.0f && y == 0.0f && z == 0.0f)
        return;
    Vec3A *pb = &bside;
    Vec3_RotateY((Vec3 *)pb, (Vec3 *)pn, -1.5707964f);
    Scale(s, *pb, x);
    Vec3A *ps = &s;
    *out += *ps;
    out->y += y;
    Scale(s, *pn, z);
    *out += *ps;
}

struct BattleView : Battle {
    REF(BattleUnit) * Us() { return units; }

    BattleCameraData *Tab() const { return camera; }
};

struct KeyMoveCamera {
    char pad0[0x48];
    int flags;
    char pad4C[0x2E4];
    Pos3W target, eye;
    char pad350[0xB0];
    Pos3W shotForward;
    int shotFrame;
    char pad414[0x30];
    int lastRandomShot;
    char pad448[0x48];
    Pos3W moveFromEye, moveFromTarget, moveToEye, moveToTarget;
    char pad4D0[4];
    int moveFrames, moveEase;
};

struct KeyMoveSetters : KeyMoveCamera {
    void SetEase(int v)
    {
        moveEase = v;
        flags |= CAMERA_DIRTY;
    }

    void SetFrames(int v)
    {
        moveFrames = v;
        flags |= CAMERA_DIRTY;
    }

    void SetFromEye(const Pos3W &v)
    {
        moveFromEye = v;
        flags |= CAMERA_DIRTY;
    }

    void SetFromTarget(const Pos3W &v)
    {
        moveFromTarget = v;
        flags |= CAMERA_DIRTY;
    }

    void SetToEye(const Pos3W &v)
    {
        moveToEye = v;
        flags |= CAMERA_DIRTY;
    }

    void SetToTarget(const Pos3W &v)
    {
        moveToTarget = v;
        flags |= CAMERA_DIRTY;
    }
};

struct CamN : KeyMoveSetters {};

inline float MaxOf(const float &a, const float &b)
{
    return a < b ? b : a;
}

inline BattleUnit *At(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline void ClampMin(Pos3W *p)
{
    using namespace vec_ops;
    p->y = MaxOf(p->y, 0.0f);
}

void GameCamera_StartKeyMove(CamN *cam, int alt)
{
    using namespace vec_ops;
    cam->shotFrame = 0;
    BattleView *battle = ((BattleView *)Battle_Get());
    if (!battle)
        return;
    Pos3W t, eye, at;
    Pos3W *pt = &t;
    Copy(t, cam->eye);
    eye = t;
    CamN *c2 = cam;
    t.x = c2->target.x;
    t.y = c2->target.y;
    t.z = c2->target.z;
    at = t;
    {
        GameCamera_SetRoll((GameCamera *)cam, 0.0f);
        GameCamera_StartRollStep((GameCamera *)cam, 0, 0.0f);
        BattleCameraMove move;
        if (!alt)
            move = battle->Tab()->endMoves[1];
        else
            move = battle->Tab()->endMoves[0];
        BattleCameraKey k0 = move.from, k1 = move.to;
        if (!At(battle->Us(), k0.unit))
            return;
        Pos3W ea, eb, ta, tb, dir;
        int un;
        BattleCameraKey e;
        int *pun = &un;
        for (int i = 0; i < 2; i++) {
            BattleCameraKey *key = i == 0 ? &k0 : &k1;
            e = *key;
            BattleUnit *unit = At(battle->Us(), e.unit);
            if (!unit)
                return;
            Pos3W *pa, *pe;
            if (i == 0) {
                pa = &ea;
                pe = &eb;
            } else {
                pa = &ta;
                pe = &tb;
            }
            BattleUnit_GetForward(unit, (Vec3 *)&dir);
            cam->shotForward = dir;
            GameCamera_GetUnitPoint((GameCamera *)cam, e.unit, e.part, (Vec3A *)pe, 0.0f, 0.0f, 0.0f);
            ClampMin(pe);
            GameCamera_PlaceAround((Camera *)cam, (Vec3WA *)pa, (const Vec3WA *)pe, (const Vec3WA *)&cam->shotForward,
                e.dist, e.pitch, e.yaw, e.fov);
            if (e.offsetX != 0.0f || e.offsetY != 0.0f || e.offsetZ != 0.0f)
                GameCamera_GetUnitPoint(
                    (GameCamera *)cam, e.unit, e.part, (Vec3A *)pe, e.offsetX, e.offsetY, e.offsetZ);
        }
        eye = ea;
        at = eb;
        if (move.frames > 0) {
            int mode = move.mode == CAMERA_EASE_LINEAR ? CAMERA_EASE_LINEAR
                       : move.mode == CAMERA_EASE_OUT  ? CAMERA_EASE_OUT
                                                       : CAMERA_EASE_IN;
            GameCamera_SetMode((GameCamera *)cam, CAMERA_MODE_MOVE, 0);
            cam->SetEase(mode);
            cam->SetFrames(move.frames);
            cam->SetFromEye(eye);
            cam->SetFromTarget(at);
            cam->SetToEye(ta);
            cam->SetToTarget(tb);
            GameCamera_ClearMove((GameCamera *)cam);
        }
        GameCamera_SetRoll((GameCamera *)cam, k0.cameraRoll);
    }
    cam->eye = eye;
    cam->target = at;
    cam->shotFrame++;
}

void GameCamera_StepRoll(GameCamera *camera)
{
    int frames;

    frames = camera->rollFrames;
    if (frames > 0) {
        camera->rollFrames = (int)(frames - 1);
        GameCamera_SetRoll(camera, GameCamera_GetRoll(camera) + camera->rollStep);
    }
}

void GameCamera_StepFov(GameCamera *camera)
{
    int frames;

    frames = camera->fovFrames;
    if (frames > 0) {
        camera->fovFrames = (int)(frames - 1);
        GameCamera_SetFov(camera, GameCamera_GetFov(camera) + (camera->fovStep * 0.017453292f));
    }
}

void GameCamera_StartShake(GameCamera *camera, int mode, int duration, float first, float second)
{
    Vec3WA pos;
    Vec3WA *p = &pos;
    pos.x = camera->eye.x;
    pos.y = camera->eye.y;
    pos.z = camera->eye.z;
    camera->shakeEye = pos;
    p->x = camera->target.x;
    p->y = camera->target.y;
    pos.z = camera->target.z;
    camera->shakeTarget = pos;
    camera->shakeMode = mode;
    if (duration == -1)
        camera->shakeForever = 1;
    else {
        camera->shakeFrames = duration;
        camera->shakeFrame = 0;
    }
    camera->shakeX = first;
    camera->shakeY = second;
    g_CameraShakeFrame = 0;
    g_CameraShakePhaseX = 0.0f;
    g_CameraShakePhaseY = 0.0f;
    camera->flags |= CAMERA_DIRTY;
}

static inline Pos3W &Pos(Vec3WA &v)
{
    using namespace vec_ops;
    return *(Pos3W *)&v;
}

static inline Pos3W &Pos(Vec3W &v)
{
    using namespace vec_ops;
    return *(Pos3W *)&v;
}

static inline void UpdateBattlePutAt(const GameCamera *cam, Pos3W *r)
{
    using namespace vec_ops;
    r->x = cam->target.x;
    r->y = cam->target.y;
    r->z = cam->target.z;
}

void GameCamera_UpdateBattle(GameCamera *cam)
{
    using namespace vec_ops;
    Pos3W t, eye, at, n;
    Pos3W *pt = &t, *pn = &n;
    t.x = cam->eye.x;
    t.y = cam->eye.y;
    t.z = cam->eye.z;
    eye = t;
    UpdateBattlePutAt(cam, &t);
    at = t;
    int active = 1;
    switch (cam->battleMode) {
    case CAMERA_BATTLE_RESET:
        cam->aroundAngle = 90.0f;
        GameCamera_GetBattleView(cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        GameCamera_SetBattleMode(cam, CAMERA_BATTLE_SMOOTH);
        break;
    case CAMERA_BATTLE_HELD:
        active = 0;
        break;
    case CAMERA_BATTLE_JUMP:
        GameCamera_GetBattleView(cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        GameCamera_SetBattleMode(cam, CAMERA_BATTLE_SMOOTH);
        break;
    case CAMERA_BATTLE_SMOOTH:
        GameCamera_GetBattleView(cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        Add(n, Pos(cam->camera.eye), (eye - Pos(cam->camera.eye)) * 0.25f);
        eye = n;
        Add(n, Pos(cam->camera.target), (at - Pos(cam->camera.target)) * 0.25f);
        at = n;
        break;
    case CAMERA_BATTLE_DIRECT:
        GameCamera_GetBattleView(cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        break;
    }
    if (active) {
        Pos(cam->eye) = eye;
        Pos(cam->target) = at;
    }
}

inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

inline float AtLeast(float a, float b)
{
    if (!(a < b))
        b = a;
    return b;
}

FORCE_INLINE void DampShake(GameCamera *camera)
{
    if (g_CameraShakeFrame < 5) {
        camera->shakeX *= 0.8f;
        camera->shakeY *= 0.8f;
    } else if (g_CameraShakeFrame < 9) {
        camera->shakeX *= 0.75f;
        camera->shakeY *= 0.75f;
    } else {
        camera->shakeX *= 0.6f;
        camera->shakeY *= 0.6f;
    }
}

FORCE_INLINE void CountShakeFrame(GameCamera *camera)
{
    if (++g_CameraShakeFrame >= 30 && camera->shakeForever)
        g_CameraShakeFrame = 30;
}

FORCE_INLINE void EndShake(GameCamera *camera, Vec3A &eye, Vec3A &target)
{
    if (++camera->shakeFrame == camera->shakeFrames) {
        if (camera->shakeMode != CAMERA_SHAKE_RANDOM_NO_RETURN) {
            eye = (*(Vec3A *)&camera->shakeEye);
            target = (*(Vec3A *)&camera->shakeTarget);
        } else
            camera->shakeFrame = -1;
    }
}

void GameCamera_UpdateShake(GameCamera *camera)
{
    if (!camera->shakeForever) {
        if (camera->shakeFrames < camera->shakeFrame || camera->shakeFrame == -1)
            return;
    }
    Vec3A eye;
    Vec3A *pa = &eye;
    Vec3A target;
    Vec3A *pb = &target;
    eye.x = camera->shakeEye.x;
    eye.y = camera->shakeEye.y;
    eye.z = camera->shakeEye.z;
    target.x = camera->shakeTarget.x;
    target.y = camera->shakeTarget.y;
    target.z = camera->shakeTarget.z;
    float zero = 0.0f;
    float shakeX = 0, shakeY = 0;
    Vec3A d;
    Vec3A *pd = &d;
    int n;
    int *pn = &n;
    int alt = 1;
    switch (camera->shakeMode) {
    case CAMERA_SHAKE_FADE_OUT: {
        float t = (float)camera->shakeFrame / (float)camera->shakeFrames;
        shakeX = Lerp(camera->shakeX, zero, t);
        shakeY = Lerp(camera->shakeY, zero, t);
        break;
    }
    case CAMERA_SHAKE_FADE_IN: {
        float t = (float)camera->shakeFrame / (float)camera->shakeFrames;
        shakeX = Lerp(zero, camera->shakeX, t);
        shakeY = Lerp(zero, camera->shakeY, t);
        break;
    }
    case CAMERA_SHAKE_DAMPED:
        alt = 0;
        shakeX = camera->shakeX * sinf(g_CameraShakePhaseX * 0.017453292f);
        shakeY = camera->shakeY * sinf(g_CameraShakePhaseY * 0.017453292f);
        g_CameraShakePhaseX += 90.0f;
        g_CameraShakePhaseY += 90.0f;
        DampShake(camera);
        camera->shakeX = AtLeast(camera->shakeX, zero);
        camera->shakeY = AtLeast(camera->shakeY, zero);
        CountShakeFrame(camera);
        eye.x += shakeX;
        target.x += shakeX;
        eye.y += shakeY;
        target.y += shakeY;
        break;
    case CAMERA_SHAKE_RANDOM:
    case CAMERA_SHAKE_RANDOM_NO_RETURN: {
        Addr event = Event_Get();
        alt = 0;
        eye = (*(Vec3A *)&camera->eye);
        target = (*(Vec3A *)&camera->target);
        Rng rng;
        g_CameraShakePhaseX = rng.Next() % 360;
        g_CameraShakePhaseY = rng.Next() % 360;
        shakeX = camera->shakeX * cosf(g_CameraShakePhaseX * 0.017453292f);
        shakeY = camera->shakeY * sinf(g_CameraShakePhaseY * 0.017453292f);
        CountShakeFrame(camera);
        if (event) {
            eye.x = camera->shakeEye.x + shakeX;
            target.x = camera->shakeTarget.x + shakeX;
            eye.y = camera->shakeEye.y + shakeY;
            target.y = camera->shakeTarget.y + shakeY;
        } else {
            eye.x += shakeX;
            target.x += shakeX;
            eye.y += shakeY;
            target.y += shakeY;
        }
        break;
    }
    default:
        shakeX = camera->shakeX;
        shakeY = camera->shakeY;
        break;
    }
    if (alt) {
        if (camera->shakeFrame % 2 == 0) {
            eye.x += shakeX;
            eye.y -= shakeY;
            target.x += shakeX;
            target.y -= shakeY;
        } else {
            eye.x -= shakeX;
            eye.y += shakeY;
            target.x -= shakeX;
            target.y += shakeY;
        }
    }
    if (!camera->shakeForever) {
        EndShake(camera, eye, target);
    }
#ifdef CCC_PORT
    FreeCamera_CalmShake(camera, &eye.x, &target.x);
#endif
    (*(Vec3A *)&camera->eye) = eye;
    (*(Vec3A *)&camera->target) = target;
#ifdef CCC_PORT
    Vibration_FollowCamera(camera);
#endif
}

static inline Pos3W &UpdateFollowPos(Vec3WA &v)
{
    using namespace vec_ops_plain;
    return *(Pos3W *)&v;
}

static inline Pos3W &UpdateFollowPos(Vec3W &v)
{
    using namespace vec_ops_plain;
    return *(Pos3W *)&v;
}

static inline const float &GetTargetHeight(const GameCamera *camera)
{
    return camera->targetHeight;
}

static inline float GetEyeHeight(const GameCamera *camera)
{
    return camera->eyeHeight;
}

struct Fv {
    float v[4];
};

inline Pos3W MulP(const Pos3W &a, float k)
{
    using namespace vec_ops_plain;
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
    return o;
}

inline void Set(Pos3W &o, float x, float y, float z)
{
    using namespace vec_ops_plain;
    o.x = x;
    o.y = y;
    o.z = z;
}

inline void Set(Pos3W &o, const Pos3W &b, float y)
{
    using namespace vec_ops_plain;
    o = b;
    o.y = y;
}

inline unsigned char IsDown(int state)
{
    int r = 0;
    if (state == PAD_PRESSED || state == PAD_HELD)
        r = true;
    return r;
}

FORCE_INLINE void TurnByPad(GameCamera *cam, float yaw, int dir)
{
    if (IsDown(g_Pad.btn[PAD_R].pressed) && IsDown(g_Pad.btn[PAD_L].pressed)) {
        cam->goalYaw = yaw + 3.1415927f;
        cam->flags |= CAMERA_TURNING_BEHIND_ACTOR;
        cam->flags |= CAMERA_TURNED_BY_PLAYER;
    } else {
        if (IsDown(g_Pad.btn[PAD_R].pressed)) {
            cam->angles.y -= g_CameraParams->fieldTurnSpeed * 0.017453292f * (float)dir;
            if (cam->angles.y <= -6.2831855f)
                cam->angles.y += 6.2831855f;
            cam->flags &= ~CAMERA_TURNING_BEHIND_ACTOR;
            cam->flags |= CAMERA_TURNED_BY_PLAYER;
        }
        if (IsDown(g_Pad.btn[PAD_L].pressed)) {
            cam->angles.y += g_CameraParams->fieldTurnSpeed * 0.017453292f * (float)dir;
            if (cam->angles.y >= 6.2831855f)
                cam->angles.y -= 6.2831855f;
            cam->flags &= ~CAMERA_TURNING_BEHIND_ACTOR;
            cam->flags |= CAMERA_TURNED_BY_PLAYER;
        }
    }
}

FORCE_INLINE void SnapBehind(GameCamera *cam, float yaw)
{
    if (cam->flags & CAMERA_SNAP_BEHIND_ACTOR) {
        cam->smoothDistance = cam->distance;
        cam->angles.y = cam->goalYaw = yaw + 3.1415927f;
        cam->flags &= ~CAMERA_SNAP_BEHIND_ACTOR;
    }
}

FORCE_INLINE void StayAboveGround(Pos3W &eye, Pos3W &ra, Pos3W &rb, Pos3W &hit)
{
    ra.x = eye.x;
    ra.y = eye.y + 100.0f;
    ra.z = eye.z;
    rb.x = eye.x;
    rb.y = eye.y - 100.0f;
    rb.z = eye.z;
    if (CollisionData_RayCast((CollisionMesh *)BgField_GetCollision(), (Vec3WA *)&ra, (Vec3WA *)&rb, COLLISION_FLOOR, 1,
            (Vec4A *)&hit, 0, 0, 0)) {
        float y = hit.y;
        if (fabs(eye.y - y) < D_089B0360)
            eye.y = y;
    }
}

FORCE_INLINE void RaiseBlockedCamera(GameCamera *cam, Pos3W &df, Pos3W &eye, Pos3W &at, float z)
{
    using namespace vec_ops_plain;
    float t = 1.0f - Length(df) / cam->smoothDistance;
    if (t < z)
        t = z;
    if (cam->mode != CAMERA_MODE_FOLLOW_ON_PATH) {
        float u = t * 0.3f;
        eye.y += u;
        at.y += u;
    } else {
        eye.y += t * 0.2f;
        at.y += t * 0.5f;
    }
}

void GameCamera_UpdateFollow(GameCamera *cam)
{
    using namespace vec_ops_plain;
    float k = cam->followRate;
    Actor *a = Actor_FindByKind(cam->actorKind);
    Pos3W n;
    if (a) {
        Pos3W pos, best, from, pts[2], hit;
        int cnt;
        Pos3W eye, at;
        if (cam->mode != CAMERA_MODE_FOLLOW_ON_PATH)
            Actor_GetPos(a, &pos);
        else {
            Actor_GetPos(a, &from);
            float *p = (float *)Field_GetPoint(cam->pathId, (Addr)&cnt);
            if (p) {
                float best_d = 999999.9f;
                int m = 0;
                for (int i = 0; i < cnt; i++, p += 3) {
                    pts[m].x = p[0];
                    pts[m].y = p[1];
                    pts[m].z = p[2];
                    m++;
                    if (m == 2) {
                        if (Segment_ClosestPoint((Vec3WA *)&hit, (const Vec3WA *)&pts[0], (const Vec3WA *)&pts[1],
                                (const Vec3WA *)&from)) {
                            Pos3W d;
                            d = hit - from;
                            float len = Length(d);
                            if (best_d <= len)
                                goto skip;
                            best_d = len;
                            best = hit;
                        skip:;
                        }
                        pts[0] = pts[1];
                        m = 1;
                    }
                }
            }
            // Original bug: best was never set when the path has less than two points.
            pos = best;
            pos.z += (from.z - best.z) * 0.25f;
            ((Fv *)&pos)->v[1] = from.y;
        }
        float yaw = Actor_GetYaw(a);
        if (cam->mode != CAMERA_MODE_FOLLOW_NO_TURNING && !(Event_IsActive() | g_GameState.pauseMode)) {
            int dir = 1;
            if (g_Save.config.cameraReversed)
                dir = -1;
            TurnByPad(cam, yaw, dir);
#ifdef CCC_PORT
            FreeCamera_Turn(cam, dir);
#endif
        }
        SnapBehind(cam, yaw);
        if (cam->flags & CAMERA_EASING_DISTANCE) {
            if (cam->distance != cam->smoothDistance) {
                cam->smoothDistance += 0.1f;
                if (cam->distance < cam->smoothDistance) {
                    cam->smoothDistance = cam->distance;
                    cam->flags &= ~CAMERA_EASING_DISTANCE;
                } else
                    k = 1.0f;
            }
        }
        if (cam->flags & CAMERA_TURNING_BEHIND_ACTOR) {
            float d = Angle_AbsDiffRad(cam->goalYaw, cam->angles.y) * 57.29578f;
            k = 1.0f;
            if (d > 15.0f)
                cam->angles.y += 0.2617994f;
            else if (d < -15.0f)
                cam->angles.y -= 0.2617994f;
            else {
                cam->angles.y = cam->goalYaw;
                cam->flags &= ~CAMERA_TURNING_BEHIND_ACTOR;
            }
        }
        if (cam->flags & CAMERA_JUMP) {
            cam->flags &= ~CAMERA_JUMP;
            k = 1.0f;
        } else if (cam->flags & CAMERA_APPROACHING) {
            cam->approachFrames--;
            k = 0.25f;
            if (cam->approachFrames == -5)
                cam->flags &= ~CAMERA_APPROACHING;
        }
        const Pos3W &pp = pos;
        at.x = pp.x;
        at.y = pp.y + GetTargetHeight(cam);
        at.z = pp.z;
        eye.x = pp.x + Vfpu_Sinf(cam->angles.y) * cam->distance;
        eye.y = pp.y;
        eye.z = pp.z + Vfpu_Cosf(cam->angles.y) * cam->distance;
        {
            Pos3W ra, rb, hit;
            StayAboveGround(eye, ra, rb, hit);
        }
        eye.y += GetEyeHeight(cam);
        Sub(n, eye, at);
        pos = n;
        Add(n, at, MulP(Normalized(pos), cam->smoothDistance));
        eye = n;
#ifdef CCC_PORT
        FreeCamera_Tilt(cam, &eye.x, &at.x);
#endif
        if (BgField_GetCollision() && ((*(int *)&g_GameState.flags) & GAME_DUNGEON)) {
            Pos3W o2, o1;
            if (CollisionGroup_RayCast((CollisionGroup *)BgField_GetCollisionList(), (Vec3WA *)&at, (Vec3WA *)&eye,
                    COLLISION_CAMERA, (Vec4A *)&o1, (Vec3WA *)&o2, 0) ||
                FieldObj_RayCast(&at, &eye, &o1, &o2)) {
                Copy(eye, o1);
                k = 1.0f;
                Pos3W df = eye - at;
                float z = 0.0f;
                RaiseBlockedCamera(cam, df, eye, at, z);
            }
        }
        if (a->options & 0x80) {
            Mat4A m;
            Model_GetWorldMatrixById((Model *)((int *)&a->model.flags), 0xD, &m);
            float y = m.m[13], d = y - a->position.y;
            if (fabs(d) > D_089B0368) {
                at.y += d * 0.45f;
                eye.y -= (y - 1.5f) * 0.5f;
                // Moves the actor up to the camera, not the camera down.
                if (a->position.y + 0.5f < eye.y)
                    a->position.y = eye.y;
                k = 1.0f;
            }
        }
        Add(n, UpdateFollowPos(cam->camera.eye), (eye - UpdateFollowPos(cam->camera.eye)) * k);
        eye = n;
        Add(n, UpdateFollowPos(cam->camera.target), (at - UpdateFollowPos(cam->camera.target)) * k);
        at = n;
        UpdateFollowPos(cam->eye) = eye;
        UpdateFollowPos(cam->target) = at;
    }
}

void GameCamera_GetBattleView(GameCamera *camera, Vec3WA *at, Vec3WA *eye, int mode)
{
    using namespace vec_ops;
    at->x = at->y = at->z = 0;
    eye->x = eye->y = eye->z = 0;
    Battle *battle = Battle_Get();
    Vec3WA dir;
    if (battle) {
        Battle_GetAxis(battle, (Pos3W *)&dir, (Pos3W *)eye);
        float len = Length(dir);
        float dist = 0, angle = 0, minDist = 0, maxDist = 0, angle0 = 0, angle1 = 0, angle2 = 0, y = 0, fov = 0;
        float roll;
        BattleCameraData *st = battle->camera;
        BattleCameraData *data = st;
        BattleCameraView *evenView = &st->evenView, *finishView = &st->finishView;
        roll = 0;
        switch (mode) {
        case CAMERA_VIEW_NORMAL:
            minDist = data->minDist;
            maxDist = data->maxDist;
            angle0 = data->angles[0];
            angle1 = data->angles[1];
            angle2 = data->angles[2];
            y = data->y;
            fov = data->fov;
            roll = data->roll;
            camera->aroundAngle = 90.0f;
            break;
        case CAMERA_VIEW_EVEN:
            minDist = evenView->minDist;
            maxDist = evenView->maxDist;
            angle0 = evenView->angles[0];
            angle1 = evenView->angles[1];
            angle2 = evenView->angles[2];
            y = evenView->y;
            fov = evenView->fov;
            roll = evenView->roll;
            camera->aroundAngle = 90.0f;
            break;
        case CAMERA_VIEW_FINISH:
            minDist = finishView->minDist;
            maxDist = finishView->maxDist;
            angle0 = finishView->angles[0];
            angle1 = finishView->angles[1];
            angle2 = finishView->angles[2];
            y = finishView->y;
            fov = finishView->fov;
            roll = finishView->roll;
            camera->aroundAngle = 90.0f;
            break;
        }
        switch (Battle_GetDistanceBand(battle, len)) {
        case 0:
            dist = minDist;
            angle = angle0;
            break;
        case 1:
            dist = 0.25f * (len - 2.0f) * (maxDist - minDist) + minDist;
            angle = angle1;
            break;
        case 2:
            dist = maxDist;
            angle = angle2;
            break;
        }
        eye->y = y;
        GameCamera_PlaceAround((Camera *)camera, at, eye, &dir, dist, angle, camera->aroundAngle, fov);
        GameCamera_SetFov(camera, 0.017453292f * fov);
        GameCamera_SetRoll(camera, roll);
    }
}

inline void Add3(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    using namespace vec_ops;
    Pos3W r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
}

inline Pos3W Nrm(const Pos3W &a)
{
    using namespace vec_ops;
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
    return o;
}

inline Pos3W NrmQ(const Pos3W &a)
{
    using namespace vec_ops;
    Pos3W o;
    Pos3W r;
    const Pos3W *q = &a;
    Vfpu_Vec3Normalize(&r, q);
    Copy(o, r);
    return o;
}

inline Pos3W PlusQ(const Pos3W &a, const Pos3W &b)
{
    using namespace vec_ops;
    Pos3W o;
    Pos3W r;
    const Pos3W *q = &b;
    Vfpu_Vec3Add(&r, &a, q);
    Copy(o, r);
    return o;
}

static inline void UpdateShotPutAt(const GameCamera *cam, Pos3W *r)
{
    using namespace vec_ops;
    r->x = cam->target.x;
    r->y = cam->target.y;
    r->z = cam->target.z;
}

inline void EaseA(float &r, const int &mode, int d, int tot, const float &a, const float &b)
{
    if (d >= tot)
        r = a + b;
    else
        switch (mode) {
        case CAMERA_EASE_LINEAR:
            if (d > 0) {
                r = a + (a + b - a) * (float)d / (float)tot;
                break;
            }
            r = a;
            break;
        case CAMERA_EASE_OUT:
            if (d > 0) {
                r = a + (a + b - a) * (float)((tot * 2 - d + 1) * d / 2) / (float)((tot + 1) * tot / 2);
                break;
            }
            r = a;
            break;
        case CAMERA_EASE_IN:
            if (d > 0) {
                r = a + (a + b - a) * (float)((d - 1) * d / 2) / (float)((tot - 1) * tot / 2);
                break;
            }
            r = a;
            break;
        }
}

inline void EaseB(float &r, const int &mode, int d, int tot, float a, const float &b)
{
    if (d >= tot)
        r = b;
    else
        switch (mode) {
        case CAMERA_EASE_LINEAR:
            r = a + (b - a) * (float)d / (float)tot;
            break;
        case CAMERA_EASE_OUT:
            r = a + (b - a) * (float)((tot * 2 - d + 1) * d / 2) / (float)((tot + 1) * tot / 2);
            break;
        case CAMERA_EASE_IN:
            r = a + (b - a) * (float)((d - 1) * d / 2) / (float)((tot - 1) * tot / 2);
            break;
        }
}

inline float Sq(float v)
{
    return v * v;
}

inline float LenB(const Pos3W &d)
{
    using namespace vec_ops;
    return Vfpu_Sqrtf(Sq(d.x) + Sq(d.y) + Sq(d.z));
}

inline void Sub3(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    using namespace vec_ops;
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Mul3(Pos3W &o, const Pos3W &a, float k)
{
    using namespace vec_ops;
    Pos3W r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

FORCE_INLINE float GetBlendRate(GameCamera *cam, int id)
{
    float k = 0.25f;
    for (unsigned int i = 0; i < 8; i++)
        if (id == cam->blendShots[i]) {
            k = cam->blendRates[i];
            break;
        }
    return k;
}

void GameCamera_UpdateShot(GameCamera *cam)
{
    using namespace vec_ops;
    Battle *b = Battle_Get();
    if (!b)
        return;
    Pos3W t;
    Pos3W *pt = &t;
    BattleCameraData *c = b->camera;
    int id = cam->shotId;
    BattleCameraShot e = c->shots[id];
    Pos3W p, q, n;
    Pos3W *pn = &n;
    t.x = cam->eye.x;
    t.y = cam->eye.y;
    t.z = cam->eye.z;
    p = t;
    UpdateShotPutAt(cam, &t);
    q = t;
    int wp = 1, wq = 1;
    if (e.kind == CAMERA_SHOT_STILL && cam->shotFrame > 0) {
        wq = 0;
        wp = 0;
    } else {
        float k = GetBlendRate(cam, id);
        int go = 1;
        if (e.kind == CAMERA_SHOT_LOOK_AFTER && cam->shotFrame > 0)
            wp = 0;
        else if (e.kind == CAMERA_SHOT_BLEND_THEN_STILL && cam->shotFrame > 0) {
            go = 0;
            wp = 0;
            wq = 0;
        } else if (e.kind == CAMERA_SHOT_FOLLOW_FOR_FRAMES && e.frames < cam->shotFrame) {
            go = 0;
            wp = 0;
            wq = 0;
        }
        if (go && GameCamera_PlaceForShot(cam, &p, (Vec3W *)&q, e)) {
            Pos(cam->shotEye) = p;
            Pos(cam->shotTarget) = q;
            if (e.kind != CAMERA_SHOT_STILL && e.kind != CAMERA_SHOT_LOOK_AFTER &&
                e.kind != CAMERA_SHOT_FOLLOW_FOR_FRAMES) {
                if (go) {
                    Add3(n, Pos(cam->camera.eye), (p - Pos(cam->camera.eye)) * k);
                    p = n;
                    Add3(n, Pos(cam->camera.target), (q - Pos(cam->camera.target)) * k);
                    q = n;
                } else {
                    p = Pos(cam->camera.eye) + (p - Pos(cam->camera.eye)) * k;
                    q = Pos(cam->camera.target) + (q - Pos(cam->camera.target)) * k;
                }
            }
        }
    }
    if (e.dollyStart > 0) {
        int d = cam->shotFrame - e.dollyStart;
        if (d >= 0) {
            float v = 0.0f;
            EaseA(v, e.mode, d, e.dollyFrames, e.dist, e.endDist);
            {
                const Pos3W &d = p - q;
                p = PlusQ(q, Nrm(d) * v);
            }
            {
                Pos3W x;
                Pos3W *px = &x;
            }
            wp = 1;
        }
    }
    if (e.orbitStart > 0) {
        int d = cam->shotFrame - e.orbitStart;
        if (d >= 0) {
            float a = 0.0f;
            float w = a;
            EaseB(w, e.mode, d, e.orbitFrames, a, e.orbitAngle);
            {
                Pos3W df, m, up;
                Pos3W *pf = &df;
                Pos3W *pm = &m;
                const Pos3W *pu = &up;
                up.x = a;
                up.y = 1.0f;
                up.z = a;
                Pos3W dir = NrmQ(p - q);
                Pos3W r;
                const Pos3W *pd = &dir;
                Sub3(df, p, q);
                float len = LenB(df);
                Vec3_RotateAxis((Vec3W *)&r, (Vec3W *)pd, (Vec3W *)pu, w * 0.017453292f);
                Mul3(df, r, len);
                Add3(m, q, df);
                p = m;
            }
        }
    }
    if (wp)
        Pos(cam->eye) = p;
    if (wq)
        Pos(cam->target) = q;
    cam->shotFrame++;
}

void GameCamera_UpdateKeyMove(CamN *camera)
{
    using namespace vec_ops;
    BattleView *battle = (BattleView *)Battle_Get();
    if (!battle)
        return;
    Pos3W t, eye, at;
    Pos3W *pt = &t;
    Copy(t, camera->eye);
    eye = t;
    CamN *c2 = camera;
    t.x = c2->target.x;
    t.y = c2->target.y;
    t.z = c2->target.z;
    at = t;
    if (camera->shotFrame == 0) {
        GameCamera_SetRoll((GameCamera *)camera, 0.0f);
        GameCamera_StartRollStep((GameCamera *)camera, 0, 0.0f);
        REF(BattleUnit) *units = battle->units;
        int row = BattleCamera_GetMoveRow(units[0], units[1]);
        BattleCameraMove move = battle->Tab()->moves[row][camera->lastRandomShot];
        BattleCameraKey k0 = move.from, k1 = move.to;
        if (!At(units, k0.unit))
            return;
        Pos3W ea, eb, ta, tb, dir;
        int un;
        BattleCameraKey e;
        int *pun = &un;
        for (int i = 0; i < 2; i++) {
            BattleCameraKey *key = i == 0 ? &k0 : &k1;
            e = *key;
            BattleUnit *unit = At(units, e.unit);
            if (!unit)
                return;
            Pos3W *pa, *pe;
            if (i == 0) {
                pa = &ea;
                pe = &eb;
            } else {
                pa = &ta;
                pe = &tb;
            }
            BattleUnit_GetForward(unit, (Vec3 *)&dir);
            camera->shotForward = dir;
            GameCamera_GetUnitPoint((GameCamera *)camera, e.unit, e.part, (Vec3A *)pe, 0.0f, 0.0f, 0.0f);
            ClampMin(pe);
            GameCamera_PlaceAround((Camera *)camera, (Vec3WA *)pa, (const Vec3WA *)pe,
                (const Vec3WA *)&camera->shotForward, e.dist, e.pitch, e.yaw, e.fov);
            if (e.offsetX != 0.0f || e.offsetY != 0.0f || e.offsetZ != 0.0f)
                GameCamera_GetUnitPoint(
                    (GameCamera *)camera, e.unit, e.part, (Vec3A *)pe, e.offsetX, e.offsetY, e.offsetZ);
        }
        eye = ea;
        at = eb;
        if (move.frames > 0) {
            int mode = move.mode == CAMERA_EASE_LINEAR ? CAMERA_EASE_LINEAR
                       : move.mode == CAMERA_EASE_OUT  ? CAMERA_EASE_OUT
                                                       : CAMERA_EASE_IN;
            GameCamera_SetMode((GameCamera *)camera, CAMERA_MODE_MOVE, 0);
            camera->SetEase(mode);
            camera->SetFrames(move.frames);
            camera->SetFromEye(eye);
            camera->SetFromTarget(at);
            camera->SetToEye(ta);
            camera->SetToTarget(tb);
            GameCamera_ClearMove((GameCamera *)camera);
        }
        GameCamera_SetRoll((GameCamera *)camera, k0.cameraRoll);
    }
    camera->eye = eye;
    camera->target = at;
    camera->shotFrame++;
}
