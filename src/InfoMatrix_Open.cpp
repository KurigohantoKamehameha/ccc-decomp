#include "game/info_matrix_funcs.h"
#include "game/mem_funcs.h"
#include "game/info_matrix_globals.h"

struct T;

bool InfoMatrix_Open(int a, int b)
{
    if (!g_InfoMatrix) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x6260);
        if (p) {
            InfoMatrix_Init((InfoMatrix *)p, a, b);
            r = p;
        }
        g_InfoMatrix = (InfoMatrix *)r;
    }
    return g_InfoMatrix != 0;
}
