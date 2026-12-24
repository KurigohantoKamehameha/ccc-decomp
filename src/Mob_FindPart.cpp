#include "game/mob_layout.h"

extern "C" {
typedef struct Part {
    char name[0x20];
} Part;

int strcmp(const char *a, const char *b);

int Mob_FindPart(MobLayout *m, const char *name)
{
    Part *p = (Part *)m->partNames;
    int i;
    if (p == 0)
        return -1;
    for (i = 0; i < m->count; i++) {
        if (strcmp(p[i].name, name) == 0)
            return i;
    }
    return -1;
}
}
