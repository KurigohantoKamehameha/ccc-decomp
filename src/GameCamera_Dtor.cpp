#include "game/funcs.h"
#include "game/game_camera.h"
extern "C" char GameCamera_vtable[1];
extern "C" void GameCamera_DtorStub(void *);
extern "C" void Camera_Dtor(void *, int);

extern "C" void GameCamera_Dtor(struct GameCamera *camera, int f)
{
    if (camera) {
        camera->vtable = (void *)GameCamera_vtable;
        GameCamera_DtorStub(camera);
        Camera_Dtor(((char *)&camera->camera), 2);
        Task_Dtor(camera, 0);
        if (f & 1)
            Mem_Free(camera);
    }
}
