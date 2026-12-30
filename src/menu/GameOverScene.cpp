#include "game/game_over_scene_funcs.h"
#include "game/game_over_scene_globals.h"
#include "game/mem_funcs.h"
#include "game/scenes.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

void *GameOverScene_Ctor(GameOverScene *scene)
{
    Task_Ctor((Task *)scene, 0);
    scene->vtable = GameOverScene_vtable;
    Task_AddChild((Task *)g_RootTask, (Task *)scene);
    Task_SetPriority((Task *)scene, 7);
    return scene;
}

void GameOverScene_Dtor(GameOverScene *gameOverScene, int flags)
{
    if (gameOverScene) {
        gameOverScene->vtable = GameOverScene_vtable;
        Task_Dtor((Task *)gameOverScene, 0);
        if (flags & 1)
            Mem_Free(gameOverScene);
    }
}
