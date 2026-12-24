#include "game/battle_hud_funcs.h"
#include "game/chunk_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {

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
        PopupDialog_SetNoPause((PopupDialog *)dialog, 1);
        PopupDialog_SetMode((PopupDialog *)dialog, 4);
        PopupDialog_SetText((PopupDialog *)dialog, (const char *)iVar1, 0);
        PopupDialog_Update((SvtSelect *)dialog);
        Sound_PlaySeIndex((Sound *)g_Sound, 0x1e, new_var, 0, 0x7f, 0x40);
    }
    return;
}
}
