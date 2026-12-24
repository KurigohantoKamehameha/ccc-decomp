#include "game/game_camera.h"

extern "C" int Camera_SetEye(int, int);
extern "C" int Camera_SetTarget(int, int);
extern "C" int Camera_GetProjection(int);
extern "C" int Camera_GetView(int);
extern "C" int GameCamera_ApplyToCamera(GameCamera *p0){ Camera_SetEye(((int)&p0->camera), ((int)&p0->eye)); Camera_SetTarget(((int)&p0->camera), ((int)&p0->target)); Camera_GetProjection(((int)&p0->camera)); int r3 = Camera_GetView(((int)&p0->camera)); return r3; }
