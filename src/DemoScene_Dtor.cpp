#include "game/scenes.h"
#include "game/demo_scene_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char DemoScene_vtable[1];

void DemoScene_Dtor(DemoScene *demoScene, int f)
{
    if (demoScene) {
        demoScene->vtable = DemoScene_vtable;
        Task_Dtor((Task *)demoScene, 0);
        if (f & 1)
            Mem_Free(demoScene);
    }
}
