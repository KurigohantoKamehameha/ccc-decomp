#include "game/event_model_slot_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *EventModelSlot_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0)) = -1;
    (*(int *)((char *)arg0 + 4)) = 0;
    (*(int *)((char *)arg0 + 8)) = -1;
    return arg0;
}

#ifdef __cplusplus
}
#endif
