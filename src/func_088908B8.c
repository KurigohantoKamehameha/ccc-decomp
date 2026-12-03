typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void func_08890874(int param_1);
undefined4 Se_Play(int param_1);

void func_088908B8(int param_1)

{
  int iVar1;

  if (*(int *)(param_1 + 0x32c) == 0) {
    *(undefined1 *)(param_1 + 0x340) = 0;
  }
  else if (*(int *)(param_1 + 0x32c) < 0) {
    *(undefined1 *)(param_1 + 0x340) = 0;
    return;
  }
  Se_Play(10);
  iVar1 = *(int *)(param_1 + 0x32c) + -1;
  *(int *)(param_1 + 0x32c) = iVar1;
  if (iVar1 < 0) {
    *(undefined4 *)(param_1 + 0x32c) = 0;
    func_08890874(param_1);
  }
  return;
}
