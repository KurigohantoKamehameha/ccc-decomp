#include "game/cam_bank.h"
#include "game/cam_bank_funcs.h"
#include "game/cam_track.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/pack_file_funcs.h"

extern "C" {
void CamAnim_Relocate(int);
}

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

void CamBank_Relocate(CamBank *camBank)
{
    int i;
    if (camBank == 0)
        return;
    for (i = 0; i < camBank->count; i++) {
        ((CamBankEntry *)camBank->items)[i].anim = (void *)PackFile_GetData((ObjFilePack *)camBank->file, i);
        if (((CamBankEntry *)camBank->items)[i].anim) {
            CamAnim_Relocate((int)(((CamBankEntry *)camBank->items)[i].anim));
            ((CamBankEntry *)camBank->items)[i].id = atoi(PackFile_GetName((ObjFilePack *)camBank->file, i));
        }
    }
}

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

struct P {
    void *v;
    int key;
};

void *CamBank_Find(CamBank *camBank, int key)
{
    int i;
    if (camBank) {
        for (i = 0; i < camBank->count; i++) {
            if (((P *)camBank->items)[i].key == key)
                return ((P *)camBank->items)[i].v;
        }
    }
    return 0;
}
