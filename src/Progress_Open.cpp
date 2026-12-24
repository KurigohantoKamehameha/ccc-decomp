#include "game/mem_funcs.h"
#include "game/progress_funcs.h"

struct T;
extern "C" struct T *g_Progress;
extern "C" void Progress_Ctor(struct T *, int);

bool Progress_Open(int a)
{
    if (!g_Progress) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0xD0);
        if (p) {
            Progress_Ctor(p, a);
            r = p;
        }
        g_Progress = r;
    }
    return g_Progress != 0;
}
