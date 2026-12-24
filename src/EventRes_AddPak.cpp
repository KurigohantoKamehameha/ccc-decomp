#include "game/event_res.h"

extern "C" {
void EventRes_AddPak(struct EventRes *o, int a, int b)
{
    int i;
    int n = o->pakCount;
    if (n < 15) {
        for (i = 0; i < 15; i++) {
            if (o->paks[i].handle == 0) {
                o->paks[i].handle = a;
                o->paks[i].id = b;
                o->pakCount = n + 1;
                break;
            }
        }
    }
}
}
