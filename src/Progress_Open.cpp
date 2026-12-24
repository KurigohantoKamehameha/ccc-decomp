#include "game/mem_funcs.h"
#include "game/progress_funcs.h"
#include "game/progress_globals.h"

struct T;

bool Progress_Open(int a)
{
    if (!g_Progress) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0xD0);
        if (p) {
            Progress_Ctor((Progress *)p, a);
            r = p;
        }
        g_Progress = (Progress *)r;
    }
    return g_Progress != 0;
}
