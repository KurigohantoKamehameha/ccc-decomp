typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;

void BattleEffectLoader_SetHouguFieldIds(int param_1,undefined4 *param_2,uint param_3)

{
  int iVar1;

  if (param_2 != (undefined4 *)0x0) {
    if (2 < param_3) {
      param_3 = 2;
    }
    iVar1 = 0;
    if (iVar1 < (int)param_3) {
      do {
        iVar1 = iVar1 + 1;
        *(undefined4 *)(param_1 + 0x3a4) = *param_2;
        param_2 = param_2 + 1;
        param_1 = param_1 + 4;
      } while (iVar1 < (int)param_3);
    }
  }
  return;
}
