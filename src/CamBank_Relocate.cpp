#include "game/cam_bank.h"
#include "game/cam_track.h"

extern "C" {
int PackFile_GetData(void *, int);
void CamAnim_Relocate(int);
const char *PackFile_GetName(void *, int);
int atoi(const char *);

void CamBank_Relocate(CamBank *camBank)
{
    int i;
    if (camBank == 0)
        return;
    for (i = 0; i < camBank->count; i++) {
        ((CamBankEntry *)camBank->items)[i].anim = (void *)PackFile_GetData(camBank->file, i);
        if (((CamBankEntry *)camBank->items)[i].anim) {
            CamAnim_Relocate((int)(((CamBankEntry *)camBank->items)[i].anim));
            ((CamBankEntry *)camBank->items)[i].id = atoi(PackFile_GetName(camBank->file, i));
        }
    }
}
}
