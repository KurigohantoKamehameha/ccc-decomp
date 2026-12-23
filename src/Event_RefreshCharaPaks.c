#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
typedef struct EventName {
    char name[128];
    unsigned char f80;
    int f84;
} EventName;
typedef struct Mgr {
    EventName a[15];
    EventName b[15];
} Mgr;

extern char D_089BD724[];
extern char D_089BD738[];
extern char D_089BD74C[];
extern char D_089BD760[];
unsigned int strlen(const char *);
int sprintf(char *, const char *, ...);
int EventRes_GetServantPakGroup(Mgr *, int);
void EventRes_ReleaseById(Mgr *, int, int);
int EventRes_GetServantPakId(Mgr *, int, int);
int EventRes_HasPakId(Mgr *, int);
int Event_RefreshCharaPaks(Mgr *m, int arg)
{
    char buf[128];
    int found = 0;
    int i;
    for (i = 0; i < 15; i++) {
        int k, v;
        if (!strlen(m->b[i].name)) continue;
        k = EventRes_GetServantPakGroup(m, m->b[i].f84);
        if (k == -1) continue;
        EventRes_ReleaseById(m, m->b[i].f84, 0);
        Event_ReleasePakById(m, m->b[i].f84);
        v = EventRes_GetServantPakId(m, arg, k);
        if (k < 6 || k >= 9) continue;
        if (g_Save.f38 == 0x11) sprintf(buf, D_089BD724, k, arg);
        else if (g_Save.f38 == 0x12) sprintf(buf, D_089BD738, k, arg);
        else if (g_Save.f38 == 0x13) sprintf(buf, D_089BD74C, k, arg);
        else sprintf(buf, D_089BD760, k, arg);
        if (EventRes_HasPakId(m, v)) continue;
        found = 1;
        Event_RequestPak(m, buf, v, 0, 0);
    }
    return found;
}
