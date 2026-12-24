#include "game/layout_set_funcs.h"
#include "game/mem_funcs.h"

extern "C" char Layout_Delete[];
extern "C" int __vec_delete(int, int, int, void *, int, int);

void LayoutSet_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    __vec_delete(p0, 3, 0x60, (&Layout_Delete), 0, 0);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)p0);
}
