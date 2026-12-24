#include "game/event_res.h"
#include "game/event_res_funcs.h"

extern "C" {
void EventRes_AddPak(EventRes *eventRes, EventLoadList *eventLoadList, int b)
{
    int i;
    int n = eventRes->pakCount;
    if (n < 15) {
        for (i = 0; i < 15; i++) {
            if (eventRes->paks[i].handle == 0) {
                eventRes->paks[i].handle = (int)eventLoadList;
                eventRes->paks[i].id = b;
                eventRes->pakCount = n + 1;
                break;
            }
        }
    }
}
}
