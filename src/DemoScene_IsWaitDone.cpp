#include "game/demo_scene_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int DemoScene_IsWaitDone(void *arg0)
{
    int temp_a1;

    temp_a1 = (*(int *)((char *)arg0 + 0x48)) - 1;
    (*(int *)((char *)arg0 + 0x48)) = temp_a1;
    if (temp_a1 < 0) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
