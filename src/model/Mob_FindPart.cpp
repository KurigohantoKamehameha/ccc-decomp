#include "game/mob_layout.h"
#include "game/libc_funcs.h"

extern "C" {
typedef struct Part {
    char name[0x20];
} Part;

int Mob_FindPart(MobLayout *layout, const char *name)
{
    Part *part = (Part *)layout->partNames;
    int i;
    if (part == 0)
        return -1;
    for (i = 0; i < layout->count; i++) {
        if (strcmp(part[i].name, name) == 0)
            return i;
    }
    return -1;
}
}
