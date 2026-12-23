#include "game/save.h"
struct O { int f0; char p[0x1C0 - 4]; void *f1C0; };
extern char D_089BD7B0[1], D_089BD7C4[1], D_089BD7D8[1], D_089BD7EC[1];
void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...); void Event_RequestPak(void *, char *, int, int, int);
int EventRes_HasPakId(void *res, int id); int EventRes_GetServantPakGroup(void *res, int id); void Event_RequestCharaPak(struct O *o, int id, unsigned char a, int n, unsigned char b);
void Event_RequestServantExPak(struct O *o, int lvl)
{
    char buf[128];
    Save *sv;
    int area;
    int id;
    int i;
    memset(buf, 0, 0x80);
    sv = &g_Save;
    if (sv->f24 == 0x26)
        area = sv->f38;
    else
        area = sv->f24;
    if (area == 0x11) {
        sprintf(buf, D_089BD7B0, lvl);
        id = 0x61;
    } else if (area == 0x12) {
        sprintf(buf, D_089BD7C4, lvl);
        id = 0x62;
    } else if (area == 0x13) {
        sprintf(buf, D_089BD7D8, lvl);
        id = 0x63;
    } else {
        sprintf(buf, D_089BD7EC, lvl);
        id = 0x64;
    }
    Event_RequestPak(o->f1C0, buf, id, 1, 0);
    for (i = 0; i < 0x3C; i++) {
        int k = i + 0x19;
        if (EventRes_HasPakId(o->f1C0, k) == 0)
            continue;
        k = EventRes_GetServantPakGroup(o->f1C0, k);
        if (k == -1)
            continue;
        if (lvl != sv->f3C)
            Event_RequestCharaPak(o, k, 1, lvl, 0);
    }
    o->f0 = 2;
}
