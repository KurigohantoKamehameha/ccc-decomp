#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char GameOverScene_vtable[1];

extern "C" void GameOverScene_Dtor(struct GameOverScene *t, int f)
{
    if (t) {
        t->vtable = GameOverScene_vtable;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
