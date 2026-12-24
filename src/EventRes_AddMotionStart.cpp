#include "game/event_file.h"

struct EventRes {
    char pad[0x2BE0];
    struct EventMotionStart e[17];
    char p2[0x2CF4 - 0x2BE0 - 17 * 16];
    int n;
};

extern "C" void EventRes_AddMotionStart(EventRes *eventRes, int a, int b, int c, unsigned char d)
{
    int n = eventRes->n;
    if (n < 15) {
        eventRes->e[n].actorId = a;
        eventRes->e[n].slot = b;
        eventRes->e[n].motionId = c;
        eventRes->e[n].loop = d;
        eventRes->n = n + 1;
    }
}
