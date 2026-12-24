#include "game/game_over_scene_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int GameOverScene_vtable;

void *GameOverScene_Ctor(GameOverScene *gameOverScene)
{
    Task_Ctor((Task *)gameOverScene, 0);
    (*(int **)((char *)gameOverScene + 0x44)) = &GameOverScene_vtable;
    Task_AddChild((Task *)g_RootTask, (Task *)gameOverScene);
    Task_SetPriority((Task *)gameOverScene, 7);
    return gameOverScene;
}

#ifdef __cplusplus
}
#endif
