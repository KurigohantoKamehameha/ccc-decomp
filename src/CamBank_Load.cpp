#include "game/cam_bank.h"
#include "game/cam_bank_funcs.h"
#include "game/mem_funcs.h"
#include "game/pack_file_funcs.h"

void *CamBank_Load(int p0)
{
    CamBank *r0 = (CamBank *)Mem_New(0xC);
    if (r0 == 0) {
        return r0;
    }
    int r1 = (int)PackFile_Load((const char *)p0, 0, 0, -1, 0, 0, 0);
    r0->file = (void *)(r1);
    int r2 = PackFile_GetCount((ObjFilePack *)r1);
    r0->count = r2;
    int r3 = (int)Mem_NewArray((r2 << 3));
    r0->items = (void *)(r3);
    CamBank_Relocate(r0);
    return r0;
}
