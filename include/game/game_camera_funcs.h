#ifndef GAME_GAME_CAMERA_FUNCS_H
#define GAME_GAME_CAMERA_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct CamN CamN;
typedef struct Camera Camera;
typedef struct GameCamera GameCamera;
typedef struct GameCameraView GameCameraView;
typedef struct Mat4 Mat4;
typedef struct Pos3W Pos3W;
typedef struct Vec3A Vec3A;
typedef struct Vec3W Vec3W;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void GameCamera_AddShotOffset(GameCamera *camera, int target, Vec3W *out, float x, float y, float z);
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
void GameCamera_Dtor(GameCamera *camera, int flag);
void GameCamera_DtorStub(void *arg0);
int GameCamera_EvalMove(GameCamera *camera, int mode, int n, Pos3W *eye, Pos3W *at);
void GameCamera_FaceTarget(GameCamera *controller);
void GameCamera_GetBattleView(GameCamera *camera, Vec3WA *at, Vec3WA *eye, int mode);
float GameCamera_GetFar(GameCamera *camera);
float GameCamera_GetFov(GameCamera *camera);
Mat4 *GameCamera_GetInverseRotation(GameCamera *camera);
float GameCamera_GetNear(GameCamera *camera);
float GameCamera_GetRoll(GameCamera *camera);
void GameCamera_GetUnitPoint(GameCamera *camera, int who, int kind, Vec3A *out, float x, float y, float z);
float GameCamera_GetYaw(GameCamera *camera);
void GameCamera_HaltShake(GameCamera *camera);
unsigned char GameCamera_IsMoveDone(GameCamera *camera);
int GameCamera_IsOrbiting(GameCamera *camera);
unsigned int GameCamera_IsShaking(GameCamera *camera);
void GameCamera_OrbitX(GameCamera *orbit, float angle);
void GameCamera_OrbitY(GameCamera *orbit, float angle);
void GameCamera_PlaceAround(Camera *camera, Vec3WA *out, const Vec3WA *at, const Vec3WA *dir, float distance, float pitch, float yaw, float fov);
void GameCamera_Register(Addr camera);
void GameCamera_Reset(void *cameraPtr);
int GameCamera_ReturnFalse(void);
void GameCamera_SetBattleMode(GameCamera *camera, int mode);
void GameCamera_SetFar(GameCamera *camera, float zFar);
void GameCamera_SetFov(GameCamera *camera, float fov);
void GameCamera_SetFovNow(Addr camera, float fov);
void GameCamera_SetNear(GameCamera *camera, float zNear);
void GameCamera_SetRoll(GameCamera *camera, float roll);
void GameCamera_SetRollNow(Addr camera, float arg1);
void GameCamera_SetShotBlend(GameCamera *camera, int index, float blendRates, int blendShots);
void GameCamera_SetShotSide(GameCamera *view, int side);
int GameCamera_SetViewMode(GameCamera *view, int mode, unsigned char force);
void GameCamera_SmoothYaw(GameCamera *motion);
void GameCamera_StartFovStep(GameCamera *camera, int fovFrames, float fovStep);
void GameCamera_StartKeyMove(CamN *cam, int alt);
void GameCamera_StartKeyMove0(Addr camera, int arg1);
void GameCamera_StartKeyMove1(Addr camera, int arg1);
void GameCamera_StartKeyShot(GameCameraView *view, int kind);
void GameCamera_StartOrbit(GameCamera *camera, int orbitXFrames, float orbitXStep, int orbitYFrames, float orbitYStep, int dollyFrames, float dollyStep);
void GameCamera_StartRollStep(GameCamera *camera, int rollFrames, float rollStep);
void GameCamera_StartShake(GameCamera *camera, int mode, int duration, float first, float second);
void GameCamera_StartShakeEx(GameCamera *camera, int mode, int duration, float first, float second, float c, float d, float e, float f);
void GameCamera_StartShot(GameCamera *camera, int id);
void GameCamera_StepFov(GameCamera *camera);
void GameCamera_StepRoll(GameCamera *camera);
int GameCamera_TestModel(char *camera, void *actor);
void GameCamera_UpdateBattle(GameCamera *cam);
void GameCamera_UpdateBattleKey(GameCameraView *view);
void GameCamera_UpdateFixed(GameCamera *camera);
void GameCamera_UpdateFollow(GameCamera *cam);
int GameCamera_UpdateIfDirty(void *camera);
void GameCamera_UpdateKeyMove(CamN *camera);
void GameCamera_UpdateMove(GameCamera *view);
void GameCamera_UpdateOnPath(GameCamera *camera);
void GameCamera_UpdateOrbit(GameCamera *camera);
void GameCamera_UpdateShake(GameCamera *camera);
void GameCamera_UpdateShot(GameCamera *cam);
#ifdef __cplusplus
void GameCamera_SetMode(GameCamera *camera, int mode, bool force);
bool GameCamera_PlaceForShot(GameCamera *camera, Pos3W *eye, Vec3W *target, struct BattleCameraShot shot);
}
#endif

#endif
