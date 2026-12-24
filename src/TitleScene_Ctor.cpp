#include "game/title_scene_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int TitleScene_vtable;

void *TitleScene_Ctor(TitleScene *titleScene)
{
    Task_Ctor((Task *)titleScene, 0);
    (*(int **)((char *)titleScene + 0x44)) = &TitleScene_vtable;
    (*(int *)((char *)titleScene + 0x48)) = -1;
    Task_AddChild((Task *)g_RootTask, (Task *)titleScene);
    Task_SetPriority((Task *)titleScene, 7);
    return titleScene;
}

#ifdef __cplusplus
}
#endif
