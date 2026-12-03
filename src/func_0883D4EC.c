typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int func_0883C830();
int func_0883FD60();
int func_0883FDC8();
int func_0890DF7C();

void func_0883D4EC(int param_1)

{
  int iVar1;
  int iVar2;

  iVar2 = 0;
  do {
    iVar1 = func_0883C830(param_1 + 0x8c,iVar2);
    if (iVar1 != 0) {
      func_0890DF7C(iVar1,0x40000,0xffffffff,func_0883FD60,func_0883FDC8);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return;
}
