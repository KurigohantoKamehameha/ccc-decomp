#include "game/vec3_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *Vec3_Copy(void *arg0, void *arg1)
{
    (*(float *)((char *)arg0 + 0)) = (float)(*(float *)((char *)arg1 + 0));
    (*(float *)((char *)arg0 + 4)) = (float)(*(float *)((char *)arg1 + 4));
    (*(float *)((char *)arg0 + 8)) = (float)(*(float *)((char *)arg1 + 8));
    return arg0;
}

#ifdef __cplusplus
}
#endif
