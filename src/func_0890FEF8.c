typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int func_0890FFD4();
int func_08910164();
int func_08910F84();
int func_08999FD0();

int func_0890FEF8(void)

{
  int iVar1;

  iVar1 = func_08910164();
  if (iVar1 < 0) {
    return -1;
  }
  iVar1 = func_08910F84();
  if (iVar1 < 0) {
    return -1;
  }
  iVar1 = func_08999FD0();
  if (iVar1 < 0) {
    return -1;
  }
  iVar1 = func_0890FFD4();
  if (iVar1 < 0) {
    return -1;
  }
  return iVar1;
}
