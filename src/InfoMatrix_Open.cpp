#include "game/funcs.h"
struct T;
extern "C" struct T *g_InfoMatrix;

extern "C" bool InfoMatrix_Open(int a, int b)
{
    if (!g_InfoMatrix) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x6260);
        if (p) {
            InfoMatrix_Init(p, a, b);
            r = p;
        }
        g_InfoMatrix = r;
    }
    return g_InfoMatrix != 0;
}
