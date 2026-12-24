#include "game/trail.h"

struct VE {
    char pad[0x1C];
    unsigned char f;
    char p[3];
};

extern "C" int Trail_CountActive(struct Trail *v)
{
    int c = 0;
    for (unsigned i = 0; i < v->count; i++)
        if (((struct VE *)v->segments)[i].f)
            c++;
    return c;
}
