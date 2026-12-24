#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/game_camera_globals.h"

void GameCamera_Dtor(GameCamera *camera, int f)
{
    if (camera) {
        camera->vtable = (void *)GameCamera_vtable;
        GameCamera_DtorStub(camera);
        Camera_Dtor(((char *)&camera->camera), 2);
        Task_Dtor((Task *)camera, 0);
        if (f & 1)
            Mem_Free(camera);
    }
}
