#include "game/trail.h"
#include "game/trail_funcs.h"

struct VE {
    char pad[0x1C];
    unsigned char f;
    char p[3];
};

int Trail_CountActive(Trail *v)
{
    int c = 0;
    for (unsigned i = 0; i < v->count; i++)
        if (((struct VE *)v->segments)[i].f)
            c++;
    return c;
}
