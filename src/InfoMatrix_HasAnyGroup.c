typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
undefined4 InfoMatrixEx_HasAvailableGroup(undefined4 *param_1,int param_2,int param_3);

undefined4 InfoMatrix_HasAnyGroup(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;

  iVar2 = 0;
  do {
    iVar1 = InfoMatrixEx_HasAvailableGroup(param_1,iVar2,param_2);
    iVar2 = iVar2 + 1;
    if (iVar1 != 0) {
      return 1;
    }
  } while (iVar2 < 0x1b);
  return 0;
}
