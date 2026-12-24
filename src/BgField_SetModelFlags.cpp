#include "game/bg_field.h"

struct BE {
    int v;
    char pad[0x6BC];
};

extern "C" void BgField_SetModelFlags(struct BgField *s, int i, int v)
{
    if (((struct BE *)s->models))
        ((struct BE *)s->models)[i].v = v;
}
