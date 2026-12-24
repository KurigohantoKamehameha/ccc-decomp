#include "game/event_res.h"

extern "C" {
extern char D_089BD700[1];
unsigned int strlen(const char *);
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void Pak_ReleaseByName(char *);
void Pak_Release(char *);
void EventRes_ClearName(EventRes *, char *);

void EventRes_ReleasePakById(EventRes *eventRes, int id)
{
    char p1[256], p2[256];
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->files2[i].name)) {
            if (eventRes->files2[i].id != id)
                continue;
            memset(p1, 0, 0xFF);
            sprintf(p1, D_089BD700, eventRes->files2[i].name);
            Pak_ReleaseByName(p1);
            Pak_Release(p1);
            EventRes_ClearName(eventRes, eventRes->files2[i].name);
        }
        if (strlen(eventRes->files[i].name)) {
            if (eventRes->files[i].id != id)
                continue;
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, eventRes->files[i].name);
            Pak_ReleaseByName(p2);
            Pak_Release(p2);
            EventRes_ClearName(eventRes, eventRes->files[i].name);
        }
    }
}
}
