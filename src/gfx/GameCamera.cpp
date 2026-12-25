#include "game/game_camera.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/angle_funcs.h"
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/battle_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/camera_params.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/game_camera_globals.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/mat4_globals.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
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

extern "C" {
void CamAnim_Apply(void *, char *, float *, char *, float, unsigned char);
extern const double D_089B0358;
}

void *GameCamera_Ctor(GameCamera *camera)
{
    Task_Ctor((Task *)camera, 0);
    camera->vtable = &GameCamera_vtable;
    Camera_Ctor((Camera *)(void *)((char *)&camera->camera));
    GameCamera_Register((int)camera);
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

void GameCamera_Register(int camera)
{
    Task_AddChild((Task *)g_RootTask, (Task *)camera);
    Task_SetPriority((Task *)camera, 1);
    GameCamera_Reset((void *)camera);
}

struct Cam {
    char p[0x48];
    int flags;
    int f4C;
    char cam[0x2E0];
    Pos3W target, eye, up;
    char q[0x20];
    Pos3W angles;
    float distance, smoothDistance, eyeHeight;
    int f39C, f3A0;
    float followRate, yawMin, yawMax, smoothYaw, smoothYawGoal;
    int smoothFrame, actorKind;
    Pos3W eyeOffset;
    int pathId, approachFrames, modeFrames, battleMode, prevBattleMode;
    float aroundAngle;
    int viewMode, f3EC, viewKind, shotId;
    char r[0x48];
    int shotPriority, lastRandomShot, blendShots[8];
    float blendRates[8];
    char t[0x50];
    int moveEase;
    char u[0x24];
    int shakeFrame;
    char v[0x20];
    unsigned char shakeForever;
    char w[0x1B];
    float roll, rollStep;
    int rollFrames;
    char x[0xC];
    float camAnimTime;
    int camAnim;
    unsigned char camAnimPaused, camAnimLoop;
};

void GameCamera_Reset(void *camera)
{
    Cam *camPtr = (Cam *)camera;
    camPtr->eye = Pos3W(0, 0, 0);
    camPtr->target = Pos3W(0, 0, 0);
    camPtr->angles = Pos3W(0, 0, 0);
    camPtr->up = Pos3W(0, 1.0f, 0);
    Camera_SetUp((Camera *)camPtr->cam, (const Vec3W *)&camPtr->up);
    Camera_SetNear((Camera *)camPtr->cam, 0.4f);
    Camera_SetFar((Camera *)camPtr->cam, 10000.0f);
    GameCamera_SetFov((GameCamera *)camPtr, 0.78539819f);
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
    GameCamera_SetMode((GameCamera *)camPtr, 1, 0);
    camPtr->battleMode = 0;
    camPtr->shotId = -1;
    camPtr->shotPriority = -1;
    camPtr->moveEase = 0;
    camPtr->actorKind = 0;
    camPtr->eyeOffset = Pos3W(0, 0, 0);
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

struct UpdateCam {
    char p00[0x48];
    int flags;
    char p4C[4];
    char camera[0x14];
    float fov;
    char p68[8];
    Pos3W viewEye, viewTarget;
    char p90[0x10];
    float roll;
    char pA4[0x27C];
    int kind;
    char p324[0xC];
    Pos3W target, eye;
    char p350[0x88];
    int modeFrames;
    char p3DC[0x104];
    Pos3W shakeEye, shakeTarget;
    char p500[0x58];
    float camAnimTime;
    void *camAnim;
    unsigned char camAnimPaused, camAnimLoop;
    char p562[0xE];
    char moveTarget[0x10];
    float moveYaw, moveScale;

    Pos3W At() const { return target; }

    Pos3W Eye() const { return eye; }

    void PutAt(Pos3W *r) const
    {
        r->x = target.x;
        r->y = target.y;
        r->z = target.z;
    }

    void PutEye(Pos3W *r) const
    {
        r->x = eye.x;
        r->y = eye.y;
        r->z = eye.z;
    }

    void SetEye(Pos3W &t, const Pos3W *v)
    {
        if (v)
            t = *v;
        eye = t;
    }

    void SetAt(Pos3W &t, const Pos3W *v)
    {
        if (v)
            t = *v;
        target = t;
    }
};

extern "C" {
void GameCamera_Update(UpdateCam *cam)
{
    using namespace vec_ops;
    int updated = 0;
    Pos3W t, u;
    Pos3W *pt = &t, *pu = &u;
    switch (cam->kind) {
    case 1:
    case 15:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateFollow((GameCamera *)cam);
        break;
    case 2:
        GameCamera_UpdateBattle((GameCameraView *)cam);
        updated = 1;
        break;
    case 3:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateFixed((GameCamera *)cam);
        break;
    case 4:
        if (g_GameState.pauseMode)
            break;
        GameCamera_UpdateMove((GameCamera *)cam);
        updated = 1;
    case 5:
        break;
    case 6:
    case 9:
        GameCamera_UpdateOnPath((GameCamera *)cam);
        break;
    case 7:
        GameCamera_UpdateShot((GameCamera *)cam);
        updated = 1;
        break;
    case 8:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateOrbit((GameCamera *)cam);
        break;
    case 11:
        GameCamera_UpdateKeyMove((CamN *)cam);
        break;
    case 12: {
        if (cam->camAnim && !cam->camAnimPaused) {
            cam->camAnimTime += cam->moveScale;
            CamAnim_Apply(
                cam->camAnim, cam->camera, &cam->camAnimTime, cam->moveTarget, cam->moveYaw, cam->camAnimLoop);
        }
        ((UpdateCam *)g_Camera)->SetEye(t, &cam->viewEye);
        ((UpdateCam *)g_Camera)->SetAt(t, &cam->viewTarget);
        GameCamera_SetFov((GameCamera *)((UpdateCam *)g_Camera), cam->fov);
        GameCamera_SetRoll((GameCamera *)((UpdateCam *)g_Camera), cam->roll);
        break;
    }
    case 13:
        GameCamera_UpdateFollow((GameCamera *)cam);
        break;
    case 14:
        GameCamera_UpdateBattleKey((GameCameraView *)cam);
        break;
    case 10:
        GameCamera_ApplyViewport((GameCamera *)cam, 0);
        break;
    }
    if (updated) {
        Copy(u, cam->eye);
        cam->shakeEye = u;
        cam->PutAt(&u);
        cam->shakeTarget = u;
    }
    GameCamera_UpdateShake((GameCamera *)cam);
    GameCamera_StepRoll((GameCamera *)cam);
    GameCamera_StepFov((GameCamera *)cam);
    GameCamera_ApplyToCamera((GameCamera *)cam);
    if (++cam->modeFrames >= 4)
        cam->flags &= ~0x100;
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

void GameCamera_SetFovNow(int camera, float fov)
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
    camera->flags = (camera->flags | 0x20);
}

void GameCamera_SmoothYaw(GameCamera *motion)
{
    if (Event_IsActive() || !(g_GameState.flags & GAME_FIELD_ACTIVE))
        return;
    switch (motion->mode) {
    case 3:
    case 5:
    case 6:
    case 9:
    case 15: {
        float target = Camera_GetYaw(&motion->camera);
        if (motion->flags & 0x40) {
            motion->smoothYaw = motion->smoothYawGoal = Camera_GetYaw(&motion->camera);
            motion->flags &= ~0x40u;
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

typedef struct CameraSystem CameraSystem;

void GameCamera_FaceTarget(GameCamera *controller)
{
    Actor *target = Actor_FindByKind(controller->actorKind);
    float degreesToRadians = 0.017453292f;
    if (target) {
        controller->angles.y = Actor_GetYaw(target) + 3.14159265f;
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        GameCamera_SetFov((GameCamera *)((CameraSystem *)g_Camera), g_CameraParams->dungeonFov * degreesToRadians);
    } else {
        GameCamera_SetFov((GameCamera *)((CameraSystem *)g_Camera), g_CameraParams->fieldFov * degreesToRadians);
    }
    controller->flags |= 0x22;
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
    case 0:
        Ease0(t, (*(Pos3W *)&camera->moveFromEye), (*(Pos3W *)&camera->moveToEye), camera, c);
        *eye = t;
        Ease0(t, (*(Pos3W *)&camera->moveFromTarget), (*(Pos3W *)&camera->moveToTarget), camera, c);
        *at = t;
        break;
    case 1:
        Ease1(t, (*(Pos3W *)&camera->moveFromEye), (*(Pos3W *)&camera->moveToEye), camera, c);
        *eye = t;
        Ease1(t, (*(Pos3W *)&camera->moveFromTarget), (*(Pos3W *)&camera->moveToTarget), camera, c);
        *at = t;
        break;
    case 2:
        Ease2(t, (*(Pos3W *)&camera->moveFromEye), (*(Pos3W *)&camera->moveToEye), camera, c);
        *eye = t;
        Ease2(t, (*(Pos3W *)&camera->moveFromTarget), (*(Pos3W *)&camera->moveToTarget), camera, c);
        *at = t;
        break;
    }
    if (camera->moveFrame >= c) {
        *eye = (*(Pos3W *)&camera->moveToEye);
        *at = (*(Pos3W *)&camera->moveToTarget);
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
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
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
        camera->flags = flags | 0x20;
        camera->shotFrame = 0;
        battle = Battle_Get();
        if (battle) {
            local = battle->camera->shots[id];
            GameCamera_SetShotSide(camera, local.side);
            GameCamera_UpdateShot(camera);
        }
    }
}

struct Fighter {
    char pad00[4];
    Fighter *opponent;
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

void GameCamera_PlaceAround(Camera *camera, Vec3WA *out, const Vec3WA *at, const Vec3WA *dir, float distance,
    float pitch, float yaw, float roll)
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
    Vec3_NormalizeXZ(dir, &a);
    Vec3_RotateY((Vec3 *)w, (Vec3 *)&a, yaw * 0.0174532924f);
    PlaceAroundScale(d, *w, distance);
    PlaceAroundAdd(e, *at, d);
    *out = e;
    out->y = h.y;
    GameCamera_SetFov((GameCamera *)camera, roll * 0.0174532924f);
}

void GameCamera_StartKeyMove1(int camera, int arg1)
{
    GameCamera_StartKeyMove((CamN *)camera, 1);
}

void GameCamera_StartKeyMove0(int camera, int arg1)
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

inline BattleUnit *Pick(BattleUnit **units, int index)
{
    if (index < 0 || index >= 4)
        return 0;
    return units[index];
}

struct UnitList {
    BattleUnit *list[4];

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
    float dist = key.dist, pitch = key.pitch, yaw = key.yaw, roll = key.roll;
    GameCamera_PlaceAround((Camera *)camera, eye, at, ((Vec3WA *)&camera->shotForward), dist, pitch, yaw, roll);
    if (key.offsetX != 0.0f || key.offsetY != 0.0f || key.offsetZ != 0.0f)
        GameCamera_GetUnitPoint(camera, key.unit, key.part, (Vec3A *)at, key.offsetX, key.offsetY, key.offsetZ);
}

void GameCamera_StartKeyShot(GameCameraView *view, int kind)
{
    using namespace vec_ops;
    int battle = (int)Battle_Get();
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
    GameCamera_SetMode(view, 5, 0);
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
    unsigned int var_a1_2;
    int new_var;
    unsigned int var_a3;
    void *var_a0;
    void *var_a1;
    var_a0 = arg0;
    var_a3 = 0;
    new_var = -1;
    var_a1 = var_a0;
    do {
        *((int *)(((signed char *)var_a1) + 0x448)) = new_var;
        var_a3 += 1;
        var_a1 = (void *)(((signed char *)var_a1) + 4);
    } while (var_a3 < 8U);
    var_a1_2 = 0;
    do {
        *((float *)(((signed char *)var_a0) + 0x468)) = 0.25f;
        var_a1_2 += 1;
        var_a0 = (void *)(((signed char *)var_a0) + 4);
    } while (var_a1_2 < 8U);
}

void GameCamera_StartShakeEx(
    GameCamera *camera, int mode, int duration, float first, float second, float c, float d, float e, float f)
{
    GameCamera_StartShake(camera, mode, duration, first, second);
    camera->f514 = e;
    camera->f518 = f;
    camera->f51C = c;
    camera->f520 = d;
    camera->flags |= 0x20;
}

void GameCamera_HaltShake(GameCamera *camera)
{
    if (camera->shakeFrame != -1 && camera->shakeMode != 4) {
        camera->eye = camera->shakeEye;
        camera->target = camera->shakeTarget;
    }
    unsigned int flags = camera->flags;
    camera->shakeFrame = -1;
    camera->shakeFrames = -1;
    ((volatile GameCamera *)camera)->shakeForever = 0;
    camera->flags = flags | 0x20;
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
    camera->flags |= 0x20;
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

void GameCamera_SetRollNow(int camera, float arg1)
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
    camera->flags = (camera->flags | 0x20);
}

struct B {
    char pad[0x44];
    virtual ~B();
    virtual void f1();
};

struct C : B {
    unsigned flags;
};

int GameCamera_UpdateIfDirty(void *camera)
{
    if (((C *)camera)->flags & 0x20) {
        ((C *)camera)->f1();
        ((C *)camera)->flags &= ~0x20;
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
    const Vec3 *q = (const Vec3 *)Field_GetPoint(camera->pathId, (int)&pointCount);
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
    if (camera->mode == 9) {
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
    BattleUnit *list[4];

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
    int battle = (int)Battle_Get();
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

typedef struct Participant {
    char pad00[4];
    struct Participant *opponent;
    struct Participant *partner;
    struct Participant *fallback;
    char pad10[4];
    int id;
} Participant;

void GameCamera_AddShotOffset(GameCamera *camera, int target, Vec3W *out, float x, float y, float z)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    Participant *first = (Participant *)battle->shotUnit;
    Participant *second = first->opponent;
    Participant *left = first->partner ? first->partner : first->fallback;
    Participant *right = second->partner ? second->partner : second->fallback;
    int firstId = first->id;
    int secondId = second->id;
    int leftValue = -1;
    if (left)
        leftValue = left->id;
    unsigned int leftId = leftValue;
    int rightValue = -1;
    if (right)
        rightValue = right->id;
    unsigned int rightId = rightValue;

    switch (target) {
    case 0:
        GameCamera_GetUnitPoint(camera, firstId, 0, (Vec3A *)out, x, y, z);
        break;
    case 1:
        GameCamera_GetUnitPoint(camera, firstId, 1, (Vec3A *)out, x, y, z);
        break;
    case 2:
        GameCamera_GetUnitPoint(camera, firstId, 2, (Vec3A *)out, x, y, z);
        break;
    case 3:
        GameCamera_GetUnitPoint(camera, secondId, 0, (Vec3A *)out, x, y, z);
        break;
    case 4:
        GameCamera_GetUnitPoint(camera, secondId, 1, (Vec3A *)out, x, y, z);
        break;
    case 5:
        GameCamera_GetUnitPoint(camera, secondId, 2, (Vec3A *)out, x, y, z);
        break;
    case 6:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(camera, leftId, 0, (Vec3A *)out, x, y, z);
        break;
    case 7:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(camera, leftId, 1, (Vec3A *)out, x, y, z);
        break;
    case 8:
        if (leftValue != -1)
            GameCamera_GetUnitPoint(camera, leftId, 2, (Vec3A *)out, x, y, z);
        break;
    case 9:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(camera, rightId, 0, (Vec3A *)out, x, y, z);
        break;
    case 10:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(camera, rightId, 1, (Vec3A *)out, x, y, z);
        break;
    case 11:
        if (rightValue != -1)
            GameCamera_GetUnitPoint(camera, rightId, 2, (Vec3A *)out, x, y, z);
        break;
    }
}

struct Cfg {
    int f0, idx, f8;
    float fC, f10, f14, f18, f1C, f20, f24;
    int rest[11];
};

struct Turn {
    char p[0x14];
    int kind;
};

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

extern "C" {
bool GameCamera_PlaceForShot(GameCamera *camera, Pos3W *eye, Vec3W *target, Cfg shot)
{
    Battle *battle = Battle_Get();
    if (battle == 0)
        return false;
    GameCamera_AddShotOffset(camera, shot.idx, target, 0.0f, 0.0f, 0.0f);
    target->y = Max(target->y, 0.0f);
    int kind = ((Turn *)battle->shotUnit)->kind;
    float z = shot.f14, x = shot.fC, y = Mirror(kind, shot.f10), w = shot.f18;
    GameCamera_PlaceAround(
        (Camera *)camera, (Vec3WA *)eye, (const Vec3WA *)target, (const Vec3WA *)&camera->shotForward, z, x, y, w);
    if (shot.f1C != 0.0f || shot.f20 != 0.0f || shot.f24 != 0.0f)
        GameCamera_AddShotOffset(camera, shot.idx, target, Flip(kind, shot.f1C), shot.f20, shot.f24);
    return true;
}
}

void GameCamera_SetMode(GameCamera *camera, int mode, bool force)
{
    camera->smoothFrame = 0;
    if (mode == camera->mode && !force)
        return;
    camera->prevMode = camera->mode;
    camera->mode = mode;
    camera->modeFrames = 0;
    camera->flags |= 0x100;
    camera->flags &= ~0x200;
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
    camera->flags |= 0x20;
    switch (camera->mode) {
    case 0:
        break;
    case 13:
        camera->pathId = 0;
    case 1: {
        Actor *actor = Actor_FindByKind(camera->actorKind);
        if (actor)
            camera->angles.y = Actor_GetYaw(actor) + 3.1415927f;
        camera->flags = 2;
        break;
    }
    case 15:
        camera->flags = 2;
        break;
    case 6:
    case 9:
        camera->pathId = 0;
        break;
    case 2:
        if (camera->prevMode != 7) {
            GameCamera_SetBattleMode(camera, 0);
        }
        camera->shotPriority = -1;
        camera->viewKind = 0;
        break;
    case 7:
    case 11:
    case 14:
        camera->shotFrame = 0;
        if (camera->mode == 11) {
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

struct BattleUnitView : BattleUnit {
    void Put(Vec3A *r) const
    {
        r->x = position.x;
        r->y = position.y;
        r->z = position.z;
    }
};

inline BattleUnitView *Pick(BattleUnitView **l, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return l[i];
}

struct GetUnitPointUnitList {
    BattleUnit *list[4];

    BattleUnit *Get(int i) { return Pick((BattleUnitView **)list, i); }
};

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

void GameCamera_GetUnitPoint(GameCamera *camera, int who, int kind, Vec3A *out, float x, float y, float z)
{
    using namespace vec_ops;
    Battle *battle = Battle_Get();
    if (!battle)
        return;
    BattleUnitView *unit = (BattleUnitView *)((GetUnitPointUnitList *)battle->units)->Get(who);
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
    case 0: {
        pt = &t;
        unit->Put(&t);
        *out = t;
    } break;
    case 1: {
        pt = &t;
        if (Chara_GetKind(unit->actor) != 2)
            Model_GetWorldMatrixById(&unit->actor->model, 4, &m);
        else
            Model_GetWorldMatrixById(&unit->actor->model, 0x385, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
        if (unit->kind == 0x57 || unit->kind == 0x58 || unit->kind == 0x59 || unit->kind == 0x5A || unit->kind == 0x5B)
            out->y += 1.0f;
        if (unit->kind == 0x7F || unit->kind == 0x80 || unit->kind == 0x81 || unit->kind == 0x82 || unit->kind == 0x83)
            out->y += 0.5f;
    } break;
    case 2: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 3: {
        pt = &t;
        {
            Battle_GetAxis(battle, (Pos3W *)pt, (Pos3W *)out);
            n = t;
        }
    } break;
    case 4: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xcd, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 5: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xce, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 6: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xcf, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 7: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd0, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 8: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd1, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 9: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd2, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 10: {
        pt = &t;
        Model_GetWorldMatrixById(&unit->actor->model, 0xd3, &m);
        SetV(*out, t, m.r.px, m.r.py, m.r.pz);
    } break;
    case 11: {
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
    BattleUnit **Us() { return units; }

    BattleCameraData *Tab() const { return camera; }
};

struct StartKeyMoveCam {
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

struct CamM : StartKeyMoveCam {
    void S4(int v)
    {
        moveEase = v;
        flags |= 0x20;
    }

    void S3(int v)
    {
        moveFrames = v;
        flags |= 0x20;
    }

    void Pa(const Pos3W &v)
    {
        moveFromEye = v;
        flags |= 0x20;
    }

    void Pb(const Pos3W &v)
    {
        moveFromTarget = v;
        flags |= 0x20;
    }

    void Pc(const Pos3W &v)
    {
        moveToEye = v;
        flags |= 0x20;
    }

    void Pd(const Pos3W &v)
    {
        moveToTarget = v;
        flags |= 0x20;
    }
};

struct CamN : CamM {};

inline float StartKeyMoveMax(const float &a, const float &b)
{
    return a < b ? b : a;
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline void ClampMin(Pos3W *p)
{
    using namespace vec_ops;
    p->y = StartKeyMoveMax(p->y, 0.0f);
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
                e.dist, e.pitch, e.yaw, e.roll);
            if (e.offsetX != 0.0f || e.offsetY != 0.0f || e.offsetZ != 0.0f)
                GameCamera_GetUnitPoint(
                    (GameCamera *)cam, e.unit, e.part, (Vec3A *)pe, e.offsetX, e.offsetY, e.offsetZ);
        }
        eye = ea;
        at = eb;
        if (move.frames > 0) {
            int mode = move.mode == 0 ? 0 : move.mode == 1 ? 1 : 2;
            GameCamera_SetMode((GameCamera *)cam, 4, 0);
            cam->S4(mode);
            cam->S3(move.frames);
            cam->Pa(eye);
            cam->Pb(at);
            cam->Pc(ta);
            cam->Pd(tb);
            GameCamera_ClearMove((GameCamera *)cam);
        }
        GameCamera_SetRoll((GameCamera *)cam, k0.cameraRoll);
    }
    cam->eye = eye;
    cam->target = at;
    cam->shotFrame++;
}
