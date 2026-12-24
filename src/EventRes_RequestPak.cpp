#include "game/event_res.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern char D_089BD6F8[1];

void EventRes_RequestPak(EventRes *eventRes, const char *name, int value, unsigned char type, unsigned char load)
{
    char buf[256];
    int i, j;
    memset(buf, 0, 0xFF);
    memcpy(buf, name, strlen(name));
    sprintf(buf, D_089BD6F8, name);
    for (i = 0; i < 15; i++) {
        if (strcmp(buf, eventRes->files[i].name) == 0 || strcmp(buf, eventRes->files2[i].name) == 0)
            return;
    }
    for (j = 0; j < 15; j++) {
        if (strlen(eventRes->files[j].name) == 0) {
            EventRes_SetName(eventRes, &eventRes->files[j], buf, type, value);
            if (load)
                Pak_Request(eventRes->files[j].name, 4, -1, 0, 0);
            else
                Pak_Request(eventRes->files[j].name, 0, -1, 0, 0);
            return;
        }
    }
}
}
