typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_089A7A10;
extern int D_089A7A24;
extern int D_089A7A38;
extern int D_089A7A4C;

undefined4 Item_IsServantCostume(int param_1,uint param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;

  param_2 = param_1 << 0x10 | param_2;
  if (param_3 == 0x11) {
    uVar2 = 0;
    puVar1 = &D_089A7A10;
    do {
      uVar2 = uVar2 + 1;
      if (*puVar1 == param_2) {
        return 1;
      }
      puVar1 = puVar1 + 1;
    } while (uVar2 < 5);
  }
  else if (param_3 == 0x12) {
    uVar2 = 0;
    puVar1 = &D_089A7A24;
    do {
      uVar2 = uVar2 + 1;
      if (*puVar1 == param_2) {
        return 1;
      }
      puVar1 = puVar1 + 1;
    } while (uVar2 < 5);
  }
  else if (param_3 == 0x13) {
    uVar2 = 0;
    puVar1 = &D_089A7A38;
    do {
      uVar2 = uVar2 + 1;
      if (*puVar1 == param_2) {
        return 1;
      }
      puVar1 = puVar1 + 1;
    } while (uVar2 < 5);
  }
  else if (param_3 == 0x14) {
    uVar2 = 0;
    puVar1 = &D_089A7A4C;
    do {
      uVar2 = uVar2 + 1;
      if (*puVar1 == param_2) {
        return 1;
      }
      puVar1 = puVar1 + 1;
    } while (uVar2 < 5);
  }
  return 0;
}
