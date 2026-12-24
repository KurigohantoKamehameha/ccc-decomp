#include "game/scenes.h"
#include "game/game_over_scene_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/game_over_scene_globals.h"

void GameOverScene_Dtor(GameOverScene *gameOverScene, int f)
{
    if (gameOverScene) {
        gameOverScene->vtable = GameOverScene_vtable;
        Task_Dtor((Task *)gameOverScene, 0);
        if (f & 1)
            Mem_Free(gameOverScene);
    }
}
