#include "game/funcs.h"
#include "game/game_camera.h"
extern "C" char GameCamera_vtable[1];
extern "C" void func_0882C17C(void *);
extern "C" void Camera_Dtor(void *, int);
extern "C" void GameCamera_Dtor(struct GameCamera *camera, int f)
{
    if (camera) {
        camera->vtable = (void *)GameCamera_vtable;
        func_0882C17C(camera);
        Camera_Dtor(((char *)&camera->camera), 2);
        List_Release(camera, 0);
        if (f & 1) Mem_Free(camera);
    }
}
