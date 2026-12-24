#include "game/event_texture_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *EventTexture_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0)) = -1;
    (*(int *)((char *)arg0 + 4)) = -1;
    return arg0;
}

#ifdef __cplusplus
}
#endif
