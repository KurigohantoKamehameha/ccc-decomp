typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Mob_SetPartFrame(int param_1,int param_2,int param_3);
void func_088E4ED8(int param_1,int param_2,int param_3,undefined4 param_4);

undefined4 func_088B9C38(int *param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  int iVar1;

  if (*param_1 != 0) {
    iVar1 = *(int *)(*param_1 + 4);
    if (iVar1 != 0) {
      Mob_SetPartFrame(iVar1,param_2,param_3 >> 0x10);
      func_088E4ED8(iVar1,param_2,param_4,param_3);
      return 1;
    }
  }
  return 0;
}
