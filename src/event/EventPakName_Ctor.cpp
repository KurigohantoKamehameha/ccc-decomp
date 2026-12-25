#include "game/event_pak_name_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *EventPakName_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0x80)) = -1;
    return arg0;
}

#ifdef __cplusplus
}
#endif
