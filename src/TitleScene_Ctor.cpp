#include "game/title_scene_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/title_scene_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *TitleScene_Ctor(TitleScene *titleScene)
{
    Task_Ctor((Task *)titleScene, 0);
    (*(int **)((char *)titleScene + 0x44)) = (int *)&TitleScene_vtable;
    (*(int *)((char *)titleScene + 0x48)) = -1;
    Task_AddChild((Task *)g_RootTask, (Task *)titleScene);
    Task_SetPriority((Task *)titleScene, 7);
    return titleScene;
}

#ifdef __cplusplus
}
#endif
