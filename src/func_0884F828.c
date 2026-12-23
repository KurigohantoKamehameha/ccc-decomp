#include "game/battle.h"

extern int func_08841D30(void *);
void func_0884F828(Battle *b)
{
    unsigned int flags = b->fF0;
    if (flags & 1) {
        void **units = b->units;
        if (units[0] && func_08841D30(units[0])) {
            unsigned int status = b->fC8;
            b->fC0 = 1;
            b->fC8 = status & ~1u;
        } else {
            b->fC0 = 0;
        }
    } else if (flags & 4) {
        unsigned int status = b->fC8;
        b->fC0 = 2;
        b->fC8 = status & ~1u;
    } else if (flags & 2) {
        unsigned int status = b->fC8;
        b->fC0 = 2;
        b->fC8 = status & ~1u;
    } else {
        b->fC0 = 0;
    }
}
