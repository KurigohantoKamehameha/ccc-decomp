#include "game/funcs.h"

struct T {
    void *vt;
};

extern "C" char D_08A2D498[1];

extern "C" void PoemBase_Dtor(void *tArg, int f)
{
    T *t = (T *)tArg;
    if (t) {
        t->vt = D_08A2D498;
        if (f & 1)
            Mem_Free(t);
    }
}
