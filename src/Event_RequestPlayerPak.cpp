#include "game/save.h"
#include "game/event.h"

extern "C" {
extern char D_089BD800[1], D_089BD814[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void EventRes_RequestPak(void *, char *, int, int, int);

void Event_RequestPlayerPak(struct Event *o, int k)
{
    if (k == 2) {
        int id = -1;
        char buf[128];
        Save *s;
        int n;
        memset(buf, 0, 0x80);
        s = &g_Save;
        n = s->playerOutfit;
        if (s->playerId == 0) {
            sprintf(buf, D_089BD800, n, k);
            id = n + 0x65;
        } else {
            int one = 1;
            if (s->playerId == one) {
                sprintf(buf, D_089BD814, n, k);
                id = n + 0x69;
            }
        }
        EventRes_RequestPak(o->res, buf, id, 1, 0);
        o->state = 2;
    }
}
}
