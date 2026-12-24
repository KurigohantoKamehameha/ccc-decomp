#include "game/funcs.h"
#include "game/title_scene_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int TitleScene_vtable;

void *TitleScene_Ctor(TitleScene *titleScene)
{
    Task_Ctor(titleScene, 0);
    (*(int **)((char *)titleScene + 0x44)) = &TitleScene_vtable;
    (*(int *)((char *)titleScene + 0x48)) = -1;
    Task_AddChild(g_RootTask, (int)(titleScene));
    Task_SetPriority(titleScene, 7);
    return titleScene;
}

#ifdef __cplusplus
}
#endif
