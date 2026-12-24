#include "game/funcs.h"
#include "game/protos.h"
extern int g_Sound;
int PopupDialog_SetText();
int PopupDialog_SetNoPause();
int PopupDialog_SetMode();
int PopupDialog_Update();
void BattleHud_OpenDialog(int param_1)
{
  int new_var;
  int iVar1;
 new_var = 1; if (new_var) { } if (1) { } if (new_var) { }
  iVar1 = Chunk_Find(param_1 + 0x710, 4);
  param_1 = param_1 + 0x5e0;
  if (iVar1 != 0)
  {
    PopupDialog_SetNoPause(param_1, 1);
    PopupDialog_SetMode(param_1, 4);
    PopupDialog_SetText(param_1, iVar1, 0);
    PopupDialog_Update(param_1);
    Sound_PlaySeIndex(g_Sound, 0x1e, new_var, 0, 0x7f, 0x40);
  }
  return;
}
