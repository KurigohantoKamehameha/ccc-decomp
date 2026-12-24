#include "game/save.h"
#include "game/event.h"

extern "C" {
extern char D_089BD828[1], D_089BD83C[1], D_089BD850[1], D_089BD864[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void EventRes_RequestPak(void *, char *, int, int, int);

void Event_RequestServantPak(struct Event *o, int k)
{
    if (k == 2) {
        char buf[128];
        int area;
        int n;
        int id;
        Save *sv;
        memset(buf, 0, 0x80);
        sv = &g_Save;
        area = sv->servantId;
        if (area == 0x26) {
            area = sv->chosenServantId;
            n = sv->chosenServantCostume;
        } else {
            n = sv->servantCostume;
        }
        if (area == 0x11) {
            sprintf(buf, D_089BD828, n, k);
            id = 0x6D;
        } else if (area == 0x12) {
            sprintf(buf, D_089BD83C, n, k);
            id = 0x6E;
        } else if (area == 0x13) {
            sprintf(buf, D_089BD850, n, k);
            id = 0x6F;
        } else {
            sprintf(buf, D_089BD864, n, k);
            id = 0x70;
        }
        EventRes_RequestPak(o->res, buf, id, 1, 0);
        o->state = 2;
    }
}
}
