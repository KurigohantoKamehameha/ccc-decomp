extern "C" {
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
 typedef int code(...); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int func_088B8A24(...);
int abs(...);

void func_088B7ECC(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;

  iVar1 = func_088B8A24(param_1,param_2);
  if (iVar1 != 0) {
    uVar2 = abs(param_3);
    uVar2 = uVar2 & 0xff;
    if (*(int *)(iVar1 + 0x28) < 0) {
      uVar2 = -uVar2;
    }
    *(uint *)(iVar1 + 0x28) = uVar2;
  }
  return;
}

}
