/* 0x08967A58 — matches SNC 1.2.7503.0 -O2. */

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
uint *func_0893AC58(int param_1, uint *param_2);
undefined4 func_08967A58(int param_1, int param_2)
{
  int new_var;
  int new_var2;
  int new_var3;
  if (((*((int *) (param_1 + 0x5c))) != 0) && ((*((int *) (param_1 + 0x154))) != 0))
  {
    new_var = param_1 + 0x80;
    new_var3 = (new_var2 = (*((int *) (param_1 + 0x5c))) + ((2 * param_2) * 2));
    func_0893AC58(new_var, (*((int *) (param_1 + 0xc4))) + (*((int *) new_var3)));
  }
  return 1;
}

