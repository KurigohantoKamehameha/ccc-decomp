#include "game/trail.h"

extern "C" {
typedef struct E {
    char p[0x1C];
    unsigned char on;
    char p2[3];
} E;

int Trail_CountActive(Trail *);

void Trail_DropOldest(Trail *s, float arg1)
{
    unsigned int i;
    if (!(s->flags & 4))
        s->flags |= 4;
    if (Trail_CountActive(s) < 2) {
        s->flags |= 2;
        return;
    }
    for (i = 0; i < s->count; i++) {
        if (((E *)s->segments)[i].on) {
            ((E *)s->segments)[i].on = 0;
            break;
        }
    }
}
}
