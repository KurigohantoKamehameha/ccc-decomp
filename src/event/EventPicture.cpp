#include "game/event_file.h"
#include "game/event_picture_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

void *EventPicture_Ctor(void *memory)
{
    EventPicture *picture = (EventPicture *)memory;
    picture->bank = -1;
    Surface_Ctor(&picture->surface);
    picture->id = -1;
    picture->negatePriority = 0;
    return picture;
}

void EventPicture_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        Surface_Dtor((Surface *)(arg0 + 0x10), 2);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}
