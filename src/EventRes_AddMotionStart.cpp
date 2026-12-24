#include "game/event_file.h"

struct T2 {
    char pad[0x2BE0];
    struct EventMotionStart e[17];
    char p2[0x2CF4 - 0x2BE0 - 17 * 16];
    int n;
};

extern "C" void EventRes_AddMotionStart(struct T2 *s, int a, int b, int c, unsigned char d)
{
    int n = s->n;
    if (n < 15) {
        s->e[n].actorId = a;
        s->e[n].slot = b;
        s->e[n].motionId = c;
        s->e[n].loop = d;
        s->n = n + 1;
    }
}
