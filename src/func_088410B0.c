/* 0x088410B0 — matches SNC 1.2.7503.0 -O2. */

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
undefined4 func_0884C7F8(void);
void func_088410B0(int param_1, int param_2)
{
  int iVar1;
  undefined4 uVar2;
  unsigned char new_var;
  iVar1 = func_0884C7F8();
  if (iVar1 != 0)
  {
    if ((param_2 < 0) || (param_2 > 3))
    {
      uVar2 = 0;
    }
    else
    {
      new_var = 0xf4;
      uVar2 = *((undefined4 *) ((iVar1 + new_var) + (param_2 * 4)));
    }
    *((undefined4 *) (param_1 + 4)) = uVar2;
  }
  return;
}

