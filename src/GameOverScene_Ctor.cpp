#include "game/funcs.h"
#include "game/game_over_scene_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int GameOverScene_vtable;

void *GameOverScene_Ctor(GameOverScene *gameOverScene)
{
    Task_Ctor(gameOverScene, 0);
    (*(int **)((char *)gameOverScene + 0x44)) = &GameOverScene_vtable;
    Task_AddChild(g_RootTask, (int)(gameOverScene));
    Task_SetPriority(gameOverScene, 7);
    return gameOverScene;
}

#ifdef __cplusplus
}
#endif
