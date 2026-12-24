#include "game/cam_bank.h"
#include "game/cam_track.h"
#include "game/cam_bank_funcs.h"
#include "game/libc_funcs.h"
#include "game/pack_file_funcs.h"

extern "C" {
void CamAnim_Relocate(int);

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
}
