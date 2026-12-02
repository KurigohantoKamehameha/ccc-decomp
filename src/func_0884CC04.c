/* 0x0884CC04 — matches SNC 1.2.7503.0 -O2. */

typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned short word;
typedef unsigned int dword;
undefined4 func_08857510(int param_1);
undefined4 func_0884CC04(int param_1)
{
  int iVar1;
  undefined4 uVar2;
  uVar2 = 0;
  *((undefined4 *) (param_1 + 0xdc)) = 8 & 0xFFFFu;
  if (!((*((int *) (param_1 + 0xc0))) == 0))
  {
    uVar2 = 1;
  }
  else
  {
    iVar1 = func_08857510(*((undefined4 *) (param_1 + 0x3e0)));
    if (iVar1 != 0)
    {
      uVar2 = 1;
    }
  }
  return uVar2;
}

