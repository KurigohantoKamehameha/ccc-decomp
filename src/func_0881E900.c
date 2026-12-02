/* 0x0881E900 — matches SNC 1.2.7503.0 -O2. */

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
undefined4 func_0893A7B8(int param_1, int *param_2);
undefined4 func_0893A7F0(int param_1, undefined4 param_2);
undefined4 func_0881E900(int param_1, uint *param_2, undefined4 param_3)
{
  unsigned char new_var;
  if (param_1 == 0)
  {
    func_0893A7F0(param_2, param_3);
    return 1;
  }
  new_var = (!param_3) && (!param_3);
  if (new_var && (!(param_3 & 0xFFFFu)))
  {
  }
  func_0893A7B8(param_2, *((undefined4 *) (param_1 + 0x14)));
  *param_2 = 2 | (*param_2);
  return 1;
}

