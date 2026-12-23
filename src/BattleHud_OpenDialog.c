#include "game/funcs.h"
#include "game/protos.h"
extern int g_Sound;
int func_08873E34();
int func_08874024();
int func_0887402C();
int func_08874300();
void BattleHud_OpenDialog(int param_1)
{
  int new_var;
  int iVar1;
 new_var = 1; if (new_var) { } if (1) { } if (new_var) { }
  iVar1 = Chunk_Find(param_1 + 0x710, 4);
  param_1 = param_1 + 0x5e0;
  if (iVar1 != 0)
  {
    func_08874024(param_1, 1);
    func_0887402C(param_1, 4);
    func_08873E34(param_1, iVar1, 0);
    func_08874300(param_1);
    Sound_PlaySeIndex(g_Sound, 0x1e, new_var, 0, 0x7f, 0x40);
  }
  return;
}
