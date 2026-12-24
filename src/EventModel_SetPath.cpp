#include "game/event_model_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void EventModel_SetPath(void *arg0, int arg1)
{
    memcpy((void *)(int)(void *)((signed char *)arg0 + 0x6C), (const void *)arg1, strlen((const char *)arg1));
    (*(int *)((char *)arg0 + 0x4C)) = 1;
}

#ifdef __cplusplus
}
#endif
