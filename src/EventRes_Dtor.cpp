#include "game/event_res_funcs.h"
#include "game/mem_funcs.h"
extern "C" char EventPicture_Dtor[];
extern "C" int __vec_delete(int, int, int, void *, int, int);

void EventRes_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    __vec_delete((p0 + 8512), 0xA, 0x70, (&EventPicture_Dtor), 0, 0);
    if ((p1 & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
    return;
}
