typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void func_0894C218(int param_1,int param_2);
int func_0894D2C0(undefined2 *param_1);
int func_0894D320(undefined2 *param_1);
void func_0894D37C(short *param_1);

void func_089413C8(int param_1)

{
  int iVar1;
  int iVar2;

  iVar2 = param_1 + 0xe0;
  iVar1 = func_0894D2C0(iVar2);
  if (iVar1 != 0) {
    do {
      func_0894C218(iVar1,param_1);
      if ((*(char *)(iVar1 + 0x23c) & 2) != 0) {
        func_0894D37C(iVar2);
      }
      iVar1 = func_0894D320(iVar2);
    } while (iVar1 != 0);
  }
  return;
}
