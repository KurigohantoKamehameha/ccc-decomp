#include "game/mem_funcs.h"
#include "game/poem_base_funcs.h"

struct T {
    void *vt;
};

extern "C" char D_08A2D498[1];

void PoemBase_Dtor(void *tArg, int f)
{
    T *t = (T *)tArg;
    if (t) {
        t->vt = D_08A2D498;
        if (f & 1)
            Mem_Free(t);
    }
}
