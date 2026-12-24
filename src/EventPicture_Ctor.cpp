#include "game/event_picture_funcs.h"
#include "game/surface_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *EventPicture_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0)) = -1;
    Surface_Ctor((Surface *)(void *)((signed char *)arg0 + 0x10));
    (*(int *)((char *)arg0 + 0x60)) = -1;
    (*(signed char *)((char *)arg0 + 0x64)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
