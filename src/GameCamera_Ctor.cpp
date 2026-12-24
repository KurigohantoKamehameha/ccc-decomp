#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/camera_funcs.h"
#include "game/task_funcs.h"
#include "game/game_camera_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *GameCamera_Ctor(GameCamera *camera)
{
    Task_Ctor((Task *)camera, 0);
    camera->vtable = &GameCamera_vtable;
    Camera_Ctor((Camera *)(void *)((char *)&camera->camera));
    GameCamera_Register((int)camera);
    return camera;
}

#ifdef __cplusplus
}
#endif
