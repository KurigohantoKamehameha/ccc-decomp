#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char TitleScene_vtable[1];

extern "C" void TitleScene_Dtor(TitleScene *titleScene, int f)
{
    if (titleScene) {
        titleScene->vtable = TitleScene_vtable;
        Task_Dtor(titleScene, 0);
        if (f & 1)
            Mem_Free(titleScene);
    }
}
