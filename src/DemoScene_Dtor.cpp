#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char DemoScene_vtable[1];

extern "C" void DemoScene_Dtor(DemoScene *demoScene, int f)
{
    if (demoScene) {
        demoScene->vtable = DemoScene_vtable;
        Task_Dtor(demoScene, 0);
        if (f & 1)
            Mem_Free(demoScene);
    }
}
