#include "game/cam_bank.h"

extern "C" CamBank *Mem_New(int);
extern "C" int PackFile_Load(int, int, int, int, int, int, int);
extern "C" int PackFile_GetCount(int);
extern "C" int Mem_NewArray(int);
extern "C" int CamBank_Relocate(CamBank *);

extern "C" void *CamBank_Load(int p0)
{
    CamBank *r0 = Mem_New(0xC);
    if (r0 == 0) {
        return r0;
    }
    int r1 = PackFile_Load(p0, 0, 0, -1, 0, 0, 0);
    r0->file = (void *)(r1);
    int r2 = PackFile_GetCount(r1);
    r0->count = r2;
    int r3 = Mem_NewArray((r2 << 3));
    r0->items = (void *)(r3);
    CamBank_Relocate(r0);
    return r0;
}
