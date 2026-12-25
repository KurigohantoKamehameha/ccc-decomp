#include "game/mob_layout.h"

extern "C" {
typedef struct M {
    int m[16];
} M;

typedef struct E {
    char p[0x1A0];
    M m;
} E;

int Mob_SetPartMatrix(MobLayout *layout, int i, const M *m)
{
    if (!layout || !((E *)layout->parts) || i < 0 || !m)
        return 0;
    ((E *)layout->parts)[i].m = *m;
    return 1;
}
}
