#include "game/event_res.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
typedef unsigned int size_t;

void EventRes_LoadPendingMotions(EventRes *eventRes)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->pakNames[i].name)) {
            if (EventRes_AddMotion(eventRes, eventRes->pakNames[i].name, eventRes->pakNames[i].id)) {
                memset(eventRes->pakNames[i].name, 0, 0x80);
                eventRes->pakNames[i].id = -1;
            }
        }
    }
}
}
