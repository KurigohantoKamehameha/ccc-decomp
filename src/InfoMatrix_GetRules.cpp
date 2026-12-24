#include "game/info_matrix_funcs.h"

struct S1 {
    char pad0[0x8];
    int rules[1];
};

extern "C" S1 g_InfoMatrixFiles;

int InfoMatrix_GetRules(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 8) == 0) {
        return 0;
    }
    return g_InfoMatrixFiles.rules[p0];
}
