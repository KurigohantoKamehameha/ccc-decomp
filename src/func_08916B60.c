/* 0x08916B60 — matches SNC 1.2.7503.0 -O2. */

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
extern int D_08ADFD54;
undefined4 func_08916B60(int param_1, int param_2)
{
  unsigned int new_var;
  new_var = 0;
  if (param_2 == (-1))
  {
    param_2 = (*((int *) (param_1 + 0x1c))) + D_08ADFD54;
  }
  *((int *) (param_1 + 0x1c)) = param_2;
  *((int *) ((*((int *) (param_1 + 8))) + (2 * ((*((int *) (param_1 + 0xc))) * 2)))) = param_2;
  *((int *) (param_1 + 0x14)) = (*((int *) (param_1 + 0x14))) + 1;
  *((int *) (param_1 + 0xc)) = ((*((int *) (param_1 + 0xc))) + 1) % (*((int *) (param_1 + 0x18)));
  return new_var;
}

