#include "game/event_res.h"

extern "C" {
extern char D_089BD700[1];
unsigned int strlen(const char *);
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void Pak_ReleaseByName(char *);
void Pak_Release(char *);
void EventRes_ClearName(EventRes *, char *);
void EventRes_CopyName(EventRes *, char *, char *);

void EventRes_ReleasePaks(EventRes *eventRes)
{
    char p1[256], p2[256];
    int i, j, k, m;
    for (i = 0; i < 15; i++)
        EventRes_ClearName(eventRes, eventRes->files3[i].name);
    j = 0;
    for (k = 0; k < 15; k++) {
        if (strlen(eventRes->files2[k].name) && j < 15) {
            EventRes_CopyName(eventRes, eventRes->files3[j].name, eventRes->files2[k].name);
            j++;
        }
        if (strlen(eventRes->files[k].name) && j < 15) {
            EventRes_CopyName(eventRes, eventRes->files3[j].name, eventRes->files[k].name);
            j++;
        }
        if (j >= 15)
            break;
    }
    for (m = 0; m < 15; m++) {
        if (strlen(eventRes->files2[m].name)) {
            memset(p1, 0, 0xFF);
            sprintf(p1, D_089BD700, eventRes->files2[m].name);
            Pak_ReleaseByName(p1);
            Pak_Release(p1);
            EventRes_ClearName(eventRes, eventRes->files2[m].name);
        }
        if (strlen(eventRes->files[m].name)) {
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, eventRes->files[m].name);
            Pak_ReleaseByName(p2);
            Pak_Release(p2);
            EventRes_ClearName(eventRes, eventRes->files[m].name);
        }
    }
}
}
