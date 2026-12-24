#include "game/event_res.h"

extern "C" {
typedef unsigned int size_t;
size_t strlen(const char *);
void *memset(void *, int, size_t);

int EventRes_AddMotion(EventRes *, char *, int);

void EventRes_LoadPendingMotions(EventRes *o)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(o->pakNames[i].name)) {
            if (EventRes_AddMotion(o, o->pakNames[i].name, o->pakNames[i].id)) {
                memset(o->pakNames[i].name, 0, 0x80);
                o->pakNames[i].id = -1;
            }
        }
    }
}
}
