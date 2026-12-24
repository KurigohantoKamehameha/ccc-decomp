#include "game/event.h"
#include "game/event_funcs.h"

extern "C" {
typedef struct E {
    int f0;
    int id;
} E;

extern int EventRes_GetCount(void *, int);
extern E *EventRes_GetEffectFile(void *, int);

int Event_HasEffectFile(Event *o, int id)
{
    int r = 0;
    int i;
    if (EventRes_GetCount(o->res, 4) > 0) {
        for (i = 0; i < 15; i++) {
            if (EventRes_GetEffectFile(o->res, i)->id == id) {
                r = 1;
                break;
            }
        }
    }
    return r;
}
}
