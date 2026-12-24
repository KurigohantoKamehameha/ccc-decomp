#include "game/funcs.h"
#include "game/event_res.h"

extern "C" {
extern char D_089BD6F8[1];
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
unsigned int strlen(const char *);
int strcmp(const char *, const char *);
int sprintf(char *, const char *, ...);
void EventRes_SetName(void *owner, EventFile *entry, const char *name, unsigned char type, int value);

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
