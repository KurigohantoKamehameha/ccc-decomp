#include "game/info_matrix_funcs.h"
#include "game/info_matrix_globals.h"

struct S1 {
    char pad0[0x8];
    int rules[1];
};

int InfoMatrix_GetRules(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 8) == 0) {
        return 0;
    }
    return ((S1 *)&g_InfoMatrixFiles)->rules[p0];
}
