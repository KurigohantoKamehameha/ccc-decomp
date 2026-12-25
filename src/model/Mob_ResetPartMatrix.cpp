#include "game/mob_layout.h"

extern "C" {
typedef struct M {
    int m[16];
} M;

typedef struct E {
    char p[0x1A0];
    M m;
} E;

int Mob_ResetPartMatrix(MobLayout *layout, int i)
{
    if (!layout || !((E *)layout->parts) || i < 0)
        return 0;
    ((E *)layout->parts)[i].m = (*(M *)&layout->matrix);
    return 1;
}
}
