#include "game/funcs.h"
#include "game/cam_bank.h"

struct In {
    void *r;
};

extern "C" void Mem_FreeHeap3(void *);

extern "C" void CamBank_Delete(CamBank *camBank)
{
    if (camBank) {
        if (camBank->items)
            Mem_FreeHeap3(camBank->items);
        if (((In *)camBank->file)) {
            File_Free((int)(((In *)camBank->file)->r));
            Mem_Free(((In *)camBank->file));
        }
        Mem_Free(camBank);
    }
}
