#ifndef GAME_GAME_CAMERA_FUNCS_H
#define GAME_GAME_CAMERA_FUNCS_H

struct CamN;
struct Camera;
struct GameCamera;
struct GameCameraView;
struct Pos3W;
struct Vec3A;
struct Vec3W;
struct Vec3WA;

extern "C" {
void GameCamera_AddShotOffset(GameCamera *context, int target, Vec3W *mode, float x, float y, float z);
void GameCamera_ApplyProjection(GameCamera *camera);
void GameCamera_ApplyToCamera(GameCamera *camera);
void GameCamera_ApplyView(GameCamera *camera);
void GameCamera_ApplyViewport(GameCamera *camera, int arg1);
void GameCamera_BuildProjection(GameCamera *camera);
void GameCamera_BuildView(GameCamera *camera);
void GameCamera_ClampYaw(GameCamera *camera, Vec3WA *out);
void GameCamera_ClearMove(GameCamera *camera);
void GameCamera_ClearShotBlends(void *arg0);
void *GameCamera_Ctor(GameCamera *camera);
void GameCamera_Dolly(GameCamera *orbit, const Vec3A *direction, float distance);
void GameCamera_DrawStub(void);
void GameCamera_Dtor(GameCamera *camera, int f);
void GameCamera_DtorStub(void *arg0);
int GameCamera_EvalMove(GameCamera *camera, int mode, int n, Pos3W *eye, Pos3W *at);
void GameCamera_FaceTarget(GameCamera *controller);
void GameCamera_GetBattleView(GameCamera *camera, Vec3WA *at, Vec3WA *eye, int mode);
void GameCamera_GetFar(GameCamera *camera);
float GameCamera_GetFov(GameCamera *camera);
void GameCamera_GetInverseRotation(GameCamera *camera);
void GameCamera_GetNear(GameCamera *camera);
float GameCamera_GetRoll(GameCamera *camera);
void GameCamera_GetUnitPoint(GameCamera *camera, int who, int kind, Vec3A *out, float x, float y, float z);
void GameCamera_GetYaw(GameCamera *camera);
void GameCamera_HaltShake(GameCamera *camera);
unsigned char GameCamera_IsMoveDone(GameCamera *camera);
int GameCamera_IsOrbiting(GameCamera *camera);
unsigned int GameCamera_IsShaking(GameCamera *camera);
void GameCamera_OrbitX(GameCamera *orbit, float angle);
void GameCamera_OrbitY(GameCamera *orbit, float angle);
void GameCamera_PlaceAround(Camera *cam, Vec3WA *out, const Vec3WA *at, const Vec3WA *dir, float dist, float pitch, float yaw, float roll);
int GameCamera_Register(int p0);
void GameCamera_Reset(void *camArg);
int GameCamera_ReturnFalse(void);
void GameCamera_SetBattleMode(GameCamera *camera, int mode);
void GameCamera_SetFar(GameCamera *camera, float arg1);
int GameCamera_SetFov(GameCamera *camera, float fov);
void GameCamera_SetFovNow(int p0, float arg1);
void GameCamera_SetMode(GameCamera *camera, int mode, bool force);
void GameCamera_SetNear(GameCamera *camera, float arg1);
void GameCamera_SetRoll(GameCamera *camera, float roll);
void GameCamera_SetRollNow(int camera, float arg1);
void GameCamera_SetShotBlend(GameCamera *camera, int i, float blendRates, int blendShots);
void GameCamera_SetShotSide(GameCamera *view, int side);
int GameCamera_SetViewMode(GameCamera *view, int mode, unsigned char force);
void GameCamera_SmoothYaw(GameCamera *motion);
void GameCamera_StartFovStep(GameCamera *camera, int fovFrames, float fovStep);
void GameCamera_StartKeyMove(CamN *cam, int alt);
void GameCamera_StartKeyMove0(int p0, int arg1);
void GameCamera_StartKeyMove1(int p0, int arg1);
void GameCamera_StartKeyShot(GameCameraView *view, int kind);
void GameCamera_StartOrbit(GameCamera *camera, int orbitXFrames, int orbitYFrames, float orbitXStep, float orbitYStep, int dollyFrames, float dollyStep);
void GameCamera_StartRollStep(GameCamera *camera, int rollFrames, float rollStep);
void GameCamera_StartShakeEx(GameCamera *camera, float a, float b, float c, float d, float e, float f, float arg7, float arg8);
void GameCamera_StartShot(GameCamera *camera, int id);
void GameCamera_StepFov(GameCamera *camera);
void GameCamera_StepRoll(GameCamera *camera);
void GameCamera_TestModel(char *s, void *actor);
void GameCamera_UpdateBattleKey(GameCameraView *view);
void GameCamera_UpdateFixed(GameCamera *camera);
int GameCamera_UpdateIfDirty(void *c);
void GameCamera_UpdateKeyMove(CamN *cam);
void GameCamera_UpdateMove(GameCamera *view);
void GameCamera_UpdateOnPath(GameCamera *camera);
void GameCamera_UpdateOrbit(GameCamera *camera);
void GameCamera_UpdateShake(GameCamera *camera);
}

#endif
