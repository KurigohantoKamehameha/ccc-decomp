#include "game/look_at_npc_funcs.h"

struct R {
    int x;
    int y;
    int z;
    int key;
};

extern "C" R D_089AC860[1];

int LookAtNpc_FindInTable1(int k, int *x, int *y)
{
    for (unsigned i = 0; i < 7; i++) {
        if (k == D_089AC860[i].key) {
            *x = D_089AC860[i].x;
            *y = D_089AC860[i].y;
            return 1;
        }
    }
    return 0;
}
