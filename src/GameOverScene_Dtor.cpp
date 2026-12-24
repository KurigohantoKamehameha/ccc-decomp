#include "game/funcs.h"
#include "game/scenes.h"
extern "C" char GameOverScene_vtable[1];

extern "C" void GameOverScene_Dtor(GameOverScene *gameOverScene, int f)
{
    if (gameOverScene) {
        gameOverScene->vtable = GameOverScene_vtable;
        Task_Dtor(gameOverScene, 0);
        if (f & 1)
            Mem_Free(gameOverScene);
    }
}
