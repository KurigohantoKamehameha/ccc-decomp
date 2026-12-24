#include "game/funcs.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int Osioki_Finish_method;
extern char s_pack_osioki_pak[1];
int Osioki_MakePakPath();
int ObjFile_FindEntry();
int Osioki_SetState();

void Osioki_ReleasePack(int param_1)

{
  undefined4 uVar1;
  int iVar2;

  Pak_Release(s_pack_osioki_pak);
  uVar1 = Osioki_MakePakPath(param_1,*(undefined4 *)(param_1 + 0x324),1);
  iVar2 = ObjFile_FindEntry(uVar1);
  if (iVar2 != 0) {
    Pak_Release(uVar1);
  }
  Osioki_SetState(param_1 + 0x2fc,&Osioki_Finish_method,0);
  return;
}
