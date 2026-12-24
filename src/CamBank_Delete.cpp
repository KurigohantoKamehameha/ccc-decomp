#include "game/funcs.h"
#include "game/cam_bank.h"

struct In {
    void *r;
};

extern "C" void Mem_FreeHeap3(void *);

extern "C" void CamBank_Delete(CamBank *o)
{
    if (o) {
        if (o->items)
            Mem_FreeHeap3(o->items);
        if (((In *)o->file)) {
            File_Free((int)(((In *)o->file)->r));
            Mem_Free(((In *)o->file));
        }
        Mem_Free(o);
    }
}
