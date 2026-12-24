#include "game/funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *Camera_Ctor(void *);
extern int GameCamera_vtable;

void *GameCamera_Ctor(GameCamera *camera)
{
    Task_Ctor(camera, 0);
    camera->vtable = &GameCamera_vtable;
    Camera_Ctor(((void *)((char *)&camera->camera)));
    GameCamera_Register((int)camera);
    return camera;
}

#ifdef __cplusplus
}
#endif
