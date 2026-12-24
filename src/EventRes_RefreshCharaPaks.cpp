#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/event_res.h"

extern "C" {
extern char D_089BD724[];
extern char D_089BD738[];
extern char D_089BD74C[];
extern char D_089BD760[];
unsigned int strlen(const char *);
int sprintf(char *, const char *, ...);
int EventRes_GetServantPakGroup(EventRes *, int);
void EventRes_ReleaseById(EventRes *, int, int);
int EventRes_GetServantPakId(EventRes *, int, int);
int EventRes_HasPakId(EventRes *, int);

int EventRes_RefreshCharaPaks(EventRes *eventRes, int arg)
{
    char buf[128];
    int found = 0;
    int i;
    for (i = 0; i < 15; i++) {
        int k, v;
        if (!strlen(eventRes->files2[i].name))
            continue;
        k = EventRes_GetServantPakGroup(eventRes, eventRes->files2[i].id);
        if (k == -1)
            continue;
        EventRes_ReleaseById(eventRes, eventRes->files2[i].id, 0);
        EventRes_ReleasePakById(eventRes, eventRes->files2[i].id);
        v = EventRes_GetServantPakId(eventRes, arg, k);
        if (k < 6 || k >= 9)
            continue;
        if (g_Save.chosenServantId == 0x11)
            sprintf(buf, D_089BD724, k, arg);
        else if (g_Save.chosenServantId == 0x12)
            sprintf(buf, D_089BD738, k, arg);
        else if (g_Save.chosenServantId == 0x13)
            sprintf(buf, D_089BD74C, k, arg);
        else
            sprintf(buf, D_089BD760, k, arg);
        if (EventRes_HasPakId(eventRes, v))
            continue;
        found = 1;
        EventRes_RequestPak(eventRes, buf, v, 0, 0);
    }
    return found;
}
}
