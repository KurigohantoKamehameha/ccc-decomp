#include "game/event_file.h"
#include "game/event_pak_name_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void *EventPakName_Ctor(void *memory)
{
    EventPakName *name = (EventPakName *)memory;
    name->id = -1;
    return name;
}

#ifdef __cplusplus
}
#endif
