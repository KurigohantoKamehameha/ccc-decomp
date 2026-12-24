#include "game/event_res.h"
#include "game/event_file.h"

extern "C" {
unsigned int strlen(const char *);
void EventRes_CopyName(struct EventRes *, struct EventFile *, char *);
void Pak_Request(void *, int, int, int, void *);
void EventRes_ClearName(struct EventRes *, char *);

void EventRes_RequestPaks(EventRes *eventRes)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->files3[i].name)) {
            EventRes_CopyName(eventRes, &eventRes->files[i], eventRes->files3[i].name);
            Pak_Request(&eventRes->files[i], 0, -1, 0, 0);
            EventRes_ClearName(eventRes, eventRes->files3[i].name);
        }
    }
}
}
