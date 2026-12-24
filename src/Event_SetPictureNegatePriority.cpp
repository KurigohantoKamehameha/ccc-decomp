#include "game/event_file.h"

extern "C" EventPicture *Event_FindPicture();

extern "C" void Event_SetPictureNegatePriority(void)
{
    EventPicture *r0 = Event_FindPicture();
    if (r0 == 0) {
        return;
    }
    r0->negatePriority = 0x1;
    return;
}
