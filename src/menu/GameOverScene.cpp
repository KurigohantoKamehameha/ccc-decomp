#include "game/game_over_scene_funcs.h"
#include "game/game_over_scene_globals.h"
#include "game/mem_funcs.h"
#include "game/scenes.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

void *GameOverScene_Ctor(GameOverScene *gameOverScene)
{
    Task_Ctor((Task *)gameOverScene, 0);
    (*(int **)((char *)gameOverScene + 0x44)) = (int *)&GameOverScene_vtable;
    Task_AddChild((Task *)g_RootTask, (Task *)gameOverScene);
    Task_SetPriority((Task *)gameOverScene, 7);
    return gameOverScene;
}

void GameOverScene_Dtor(GameOverScene *gameOverScene, int f)
{
    if (gameOverScene) {
        gameOverScene->vtable = GameOverScene_vtable;
        Task_Dtor((Task *)gameOverScene, 0);
        if (f & 1)
            Mem_Free(gameOverScene);
    }
}
