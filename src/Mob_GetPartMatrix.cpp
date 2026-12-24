#include "game/mob_layout.h"

struct E {
    char pad[0x10];
    int f10;
    char pad2[0x1A0 - 0x14];
    int matrix;
    char pad3[0x1D0 - 0x1A4];
    float v[3];
    char pad4[0x1E0 - 0x1DC];
};

extern "C" int Mob_GetPartMatrix(MobLayout *g, int i, int **out)
{
    if (g && ((E *)g->parts) && i >= 0) {
        *out = &((E *)g->parts)[i].matrix;
        return 1;
    }
    return 0;
}
