/* 0x0884A8DC — matches SNC 1.2.7503.0 -O2. */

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
undefined4 func_0883CC1C(undefined4 param_1);
void func_088FD8D0(uint *param_1, char *param_2, volatile unsigned short param_3);
void func_0884A8DC(int param_1, undefined4 param_2, undefined1 param_3)
{
  undefined4 new_var2;
  int *new_var;
  int *piVar1;
  new_var2 = func_0883CC1C(0);
  new_var = (int *) new_var2;
  piVar1 = new_var;
  if (piVar1 != ((int *) 0x0))
  {
    func_088FD8D0(((*piVar1) + (param_1 * 0x6c0)) + 0x10, param_2, (0, param_3));
  }
  return;
}

