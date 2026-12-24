#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern int g_Sound;
int PopupDialog_SetText(...);
int PopupDialog_SetNoPause(...);
int PopupDialog_SetMode(...);
int PopupDialog_Update(...);

void BattleHud_OpenDialog(int dialog)
{
    int new_var;
    int iVar1;
    new_var = 1;
    if (new_var) {
    }
    if (1) {
    }
    if (new_var) {
    }
    iVar1 = (int)Chunk_Find((int *)(dialog + 0x710), 4);
    dialog = dialog + 0x5e0;
    if (iVar1 != 0) {
        PopupDialog_SetNoPause(dialog, 1);
        PopupDialog_SetMode(dialog, 4);
        PopupDialog_SetText(dialog, iVar1, 0);
        PopupDialog_Update(dialog);
        Sound_PlaySeIndex((void *)g_Sound, 0x1e, new_var, 0, 0x7f, 0x40);
    }
    return;
}
}
