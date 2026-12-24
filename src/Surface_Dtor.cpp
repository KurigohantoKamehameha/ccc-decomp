#include "game/funcs.h"
struct T { char pad[68]; void *vt; };
extern "C" char Surface_vtable[1];
extern "C" void Surface_Dtor(struct T *t, int f)
{
    if (t) {
        t->vt = Surface_vtable;
        if (f & 1) Mem_Free(t);
    }
}
