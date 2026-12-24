#include "game/event_file.h"
#include "game/event_funcs.h"

void Event_SetPictureNegatePriority(int *arg0, int arg1)
{
    EventPicture *r0 = (EventPicture *)Event_FindPicture((Event *)arg0, arg1);
    if (r0 == 0) {
        return;
    }
    r0->negatePriority = 0x1;
    return;
}
