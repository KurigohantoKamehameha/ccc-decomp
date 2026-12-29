#include "game/event_file.h"
#include "game/event_texture_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void *EventTexture_Ctor(void *memory)
{
    EventHandle *texture = (EventHandle *)memory;
    texture->handle = -1;
    texture->id = -1;
    return texture;
}

#ifdef __cplusplus
}
#endif
