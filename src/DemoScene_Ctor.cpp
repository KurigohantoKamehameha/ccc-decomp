#include "game/demo_scene_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/demo_scene_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *DemoScene_Ctor(DemoScene *demoScene)
{
    Task_Ctor((Task *)demoScene, 0);
    (*(int **)((char *)demoScene + 0x44)) = (int *)&DemoScene_vtable;
    (*(int *)((char *)demoScene + 0x48)) = 0;
    (*(signed char *)((char *)demoScene + 0x4C)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)demoScene);
    Task_SetPriority((Task *)demoScene, 7);
    return demoScene;
}

#ifdef __cplusplus
}
#endif
