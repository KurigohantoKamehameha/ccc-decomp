#include "game/day_funcs.h"
#include "game/sound_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/sound_globals.h"

extern "C" {

void TriggerGet_PlaySe(TriggerGet *triggerGet)
{
    int param_1 = (int)triggerGet;
    unsigned int uVar1;
    int iVar2;
    iVar2 = -1;
    if ((*((int *)((*((int *)(param_1 + 0x48))) + 0x20))) == 0xe00) {
        uVar1 = Day_GetRound();
        switch (uVar1) {
        case 1:
            iVar2 = 0x7d;
            break;

        case 2:
            iVar2 = 0x7f;
            break;

            if (0) {
            }
        case 3:
            iVar2 = 0x81;
            break;

        case 4:
            iVar2 = 0x83;
            break;

        case 5:
            iVar2 = 0x85;
            break;

        case 6:
            iVar2 = 0x87;
            break;

        case 7:
            iVar2 = 0x89;
        }

        if (iVar2 != (-1)) {
            Sound_PlaySeIndex((Sound *)g_Sound, iVar2, uVar1 = '\0', 0, 0x7f, 0x40);
        }
    }
    return;
}
}
