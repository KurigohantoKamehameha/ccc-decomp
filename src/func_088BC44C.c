/* 0x088BC44C — matches SNC 1.2.7503.0 -O2. */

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
unsigned char func_088BC44C(int *param_1, int *param_2)
{
  undefined4 uVar1;
  if ((param_1 == ((int *) 0x0)) || ((long) (param_2 == ((int *) 0x0))))
  {
    return 0;
  }
  uVar1 = 0;
  if (((*param_1) == (*param_2)) && (param_1[1] == param_2[1]))
  {
    uVar1 = 1;
  }
  return uVar1;
}

