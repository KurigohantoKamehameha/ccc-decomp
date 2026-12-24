#include "game/cam_bank.h"
#include "game/cam_track.h"

extern "C" {
int PackFile_GetData(void *, int);
void CamAnim_Relocate(int);
const char *PackFile_GetName(void *, int);
int atoi(const char *);

void CamBank_Relocate(CamBank *s)
{
    int i;
    if (s == 0)
        return;
    for (i = 0; i < s->count; i++) {
        ((CamBankEntry *)s->items)[i].anim = (void *)PackFile_GetData(s->file, i);
        if (((CamBankEntry *)s->items)[i].anim) {
            CamAnim_Relocate((int)(((CamBankEntry *)s->items)[i].anim));
            ((CamBankEntry *)s->items)[i].id = atoi(PackFile_GetName(s->file, i));
        }
    }
}
}
