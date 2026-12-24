#include "game/scenes.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/title_scene_funcs.h"
extern "C" char TitleScene_vtable[1];

void TitleScene_Dtor(TitleScene *titleScene, int f)
{
    if (titleScene) {
        titleScene->vtable = TitleScene_vtable;
        Task_Dtor((Task *)titleScene, 0);
        if (f & 1)
            Mem_Free(titleScene);
    }
}
