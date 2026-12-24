struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} };
extern "C" {
struct Cam { char p[0x48]; int flags; int f4C; char cam[0x2E0]; V target, eye, up; char q[0x20]; V angles; float distance, smoothDistance, f398; int f39C, f3A0; float followRate, yawMin, yawMax, smoothYaw, smoothYawGoal; int smoothFrame, actorKind; V eyeOffset; int pathId, approachFrames, modeFrames, battleMode, prevBattleMode; float aroundAngle; int viewMode, f3EC, viewKind, shotId; char r[0x48]; int shotPriority, lastRandomShot, blendShots[8]; float blendRates[8]; char t[0x50]; int moveEase; char u[0x24]; int shakeFrame; char v[0x20]; unsigned char shakeForever; char w[0x1B]; float roll, rollStep; int rollFrames; char x[0xC]; float camAnimTime; int camAnim; unsigned char camAnimPaused, camAnimLoop; };
void Camera_SetUp(void *, const V *);
void Camera_SetNear(void *, float);
void Camera_SetFar(void *, float);
void GameCamera_SetFov(void *, float);
void GameCamera_SetMode(void *, int, int);
}
extern "C" void GameCamera_Reset(Cam *cam)
{
    cam->eye = V(0, 0, 0);
    cam->target = V(0, 0, 0);
    cam->angles = V(0, 0, 0);
    cam->up = V(0, 1.0f, 0);
    Camera_SetUp(cam->cam, &cam->up);
    Camera_SetNear(cam->cam, 0.4f);
    Camera_SetFar(cam->cam, 10000.0f);
    GameCamera_SetFov(cam, 0.78539819f);
    cam->followRate = 0.25f;
    cam->flags = 0;
    cam->distance = 8.0f;
    cam->smoothDistance = 8.0f;
    cam->f398 = 5.0f;
    cam->yawMin = 0;
    cam->yawMax = 360.0f;
    cam->smoothYaw = 0;
    cam->smoothFrame = 0;
    cam->smoothYawGoal = 0;
    cam->angles.y = 3.14159274f;
    cam->shakeFrame = -1;
    GameCamera_SetMode(cam, 1, 0);
    cam->battleMode = 0;
    cam->shotId = -1;
    cam->shotPriority = -1;
    cam->moveEase = 0;
    cam->actorKind = 0;
    cam->eyeOffset = V(0, 0, 0);
    cam->pathId = 0;
    cam->viewMode = 0;
    cam->aroundAngle = 0;
    cam->lastRandomShot = -1;
    for (unsigned int i = 0; i < 8; ++i)
        cam->blendShots[i] = -1;
    for (unsigned int i = 0; i < 8; i++)
        cam->blendRates[i] = 0.25f;
    cam->roll = 0;
    cam->rollStep = 0;
    cam->rollFrames = 0;
    cam->camAnimTime = 0;
    cam->camAnim = 0;
    cam->camAnimLoop = 0;
    cam->shakeForever = 0;
    cam->modeFrames = 0;
}
