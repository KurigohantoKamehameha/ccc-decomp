#include "game/event_file.h"
#include "game/event_actor_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void *EventActor_Ctor(void *memory)
{
    EventHandle *actor = (EventHandle *)memory;
    actor->handle = -1;
    actor->id = -1;
    return actor;
}

#ifdef __cplusplus
}
#endif
