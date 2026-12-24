#include "game/funcs.h"
#include "game/demo_scene_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int DemoScene_vtable;

void *DemoScene_Ctor(DemoScene *demoScene)
{
    Task_Ctor(demoScene, 0);
    (*(int **)((char *)demoScene + 0x44)) = &DemoScene_vtable;
    (*(int *)((char *)demoScene + 0x48)) = 0;
    (*(signed char *)((char *)demoScene + 0x4C)) = 0;
    Task_AddChild(g_RootTask, (int)(demoScene));
    Task_SetPriority(demoScene, 7);
    return demoScene;
}

#ifdef __cplusplus
}
#endif
