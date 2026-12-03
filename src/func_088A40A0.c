typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
#define false 0
uint Flag_Get(uint param_1);

bool func_088A40A0(undefined4 param_1)

{
  int iVar1;

  switch(param_1) {
  case 0:
    iVar1 = Flag_Get(0x4e);
    return iVar1 != 0;
  case 1:
    iVar1 = Flag_Get(0x4f);
    return iVar1 != 0;
  case 2:
    iVar1 = Flag_Get(0x50);
    return iVar1 != 0;
  case 3:
    iVar1 = Flag_Get(0x51);
    return iVar1 != 0;
  case 4:
    iVar1 = Flag_Get(0x53);
    return iVar1 != 0;
  case 5:
    iVar1 = Flag_Get(0x52);
    return iVar1 != 0;
  case 6:
    iVar1 = Flag_Get(0x54);
    return iVar1 != 0;
  case 7:
    iVar1 = Flag_Get(0x56);
    return iVar1 != 0;
  case 8:
    iVar1 = Flag_Get(0x57);
    return iVar1 != 0;
  default:
    return false;
  }
}
