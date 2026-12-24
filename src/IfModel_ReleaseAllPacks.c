#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned char undefined;
typedef unsigned char undefined1;
extern char s_pack_s_pak[1];
extern int g_IfModelNames;
int sprintf();
void IfModel_ReleaseAllPacks(void)
{
  undefined **ppuVar1;
  int iVar2;
  char *new_var;
  undefined1 auStack_110[256];
  iVar2 = 0;
  new_var = s_pack_s_pak;
  ppuVar1 = &g_IfModelNames;
  do
  {
    sprintf(auStack_110, new_var, *ppuVar1);
    Pak_ReleaseByName(auStack_110);
    Pak_Release(auStack_110);
    iVar2 = iVar2 + 1;
    ppuVar1 = ppuVar1 + 1;
  }
  while (iVar2 < 5);
  return;
}
