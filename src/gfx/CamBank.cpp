#include "game/cam_bank.h"
#include "game/cam_anim_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/cam_track.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/pack_file_funcs.h"

void *CamBank_Load(int path)
{
    CamBank *camBank = (CamBank *)Mem_New(0xC);
    if (camBank == 0) {
        return camBank;
    }
    int file = (int)PackFile_Load((const char *)path, 0, 0, -1, 0, 0, 0);
    camBank->file = (void *)file;
    int count = PackFile_GetCount((ObjFilePack *)file);
    camBank->count = count;
    int items = (int)Mem_NewArray((count << 3));
    camBank->items = (void *)items;
    CamBank_Relocate(camBank);
    return camBank;
}

void CamBank_Relocate(CamBank *camBank)
{
    int i;
    if (camBank == 0)
        return;
    for (i = 0; i < camBank->count; i++) {
        ((CamBankEntry *)camBank->items)[i].anim = (void *)PackFile_GetData((ObjFilePack *)camBank->file, i);
        if (((CamBankEntry *)camBank->items)[i].anim) {
            CamAnim_Relocate((CamAnim *)(int)(((CamBankEntry *)camBank->items)[i].anim));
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
