#include "game/look_at_npc_funcs.h"

extern "C" {
extern int D_089AC944;
}

struct R {
    int x;
    int y;
    int z;
    int key;
};

extern "C" {
extern R D_089AC860[1];
}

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

int LookAtNpc_FindInTable2(int arg0, int *arg1, int *arg2)
{
    int *var_a3;
    unsigned int var_t0;

    var_t0 = 0;
    var_a3 = &D_089AC944;
loop_1:
    var_t0 += 1;
    if (arg0 != (*(int *)((char *)var_a3 + 0xC))) {
        var_a3 += 4;
        if (var_t0 >= 6U) {
            return 0;
        }
        goto loop_1;
    }
    *arg1 = (*(int *)((char *)var_a3 + 0));
    *arg2 = (*(int *)((char *)var_a3 + 4));
    return 1;
}
