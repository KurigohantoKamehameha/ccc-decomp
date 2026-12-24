#include "game/cam_bank.h"
#include "game/cam_bank_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"

struct In {
    void *r;
};

void CamBank_Delete(CamBank *camBank)
{
    if (camBank) {
        if (camBank->items)
            Mem_FreeHeap3(camBank->items);
        if (((In *)camBank->file)) {
            File_Free((void *)(int)(((In *)camBank->file)->r));
            Mem_Free(((In *)camBank->file));
        }
        Mem_Free(camBank);
    }
}
