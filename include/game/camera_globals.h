#ifndef GAME_CAMERA_GLOBALS_H
#define GAME_CAMERA_GLOBALS_H

typedef struct CameraParams CameraParams;
typedef struct GameCamera GameCamera;

#ifdef __cplusplus
extern "C" {
#endif
extern GameCamera *g_Camera;
extern CameraParams *g_CameraParams;
extern int g_CameraShakeFrame;
extern float g_CameraShakePhaseX;
extern float g_CameraShakePhaseY;
#ifdef __cplusplus
}
#endif

#endif
