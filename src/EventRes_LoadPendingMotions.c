#include "game/event_res.h"

typedef unsigned int size_t;
size_t strlen(const char *);
void *memset(void *, int, size_t);


int EventRes_AddMotion(EventRes *, char *, int);
void EventRes_LoadPendingMotions(EventRes *o)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(o->memories[i].name)) {
            if (EventRes_AddMotion(o, o->memories[i].name, o->memories[i].id)) {
                memset(o->memories[i].name, 0, 0x80);
                o->memories[i].id = -1;
            }
        }
    }
}
