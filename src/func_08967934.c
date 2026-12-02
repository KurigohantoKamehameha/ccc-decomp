/* 0x08967934 — matches SNC 1.2.7503.0 -O2. */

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
undefined4 *func_08967934(int param_1, int param_2, undefined4 *param_3)
{
  undefined4 *puVar1;
  unsigned int new_var2;
  int *new_var;
  int *piVar2;
  piVar2 = *((int **) (param_1 + 0x54));
  new_var = (int *) 0x0;
  if (((piVar2 == new_var) || ((*piVar2) <= param_2)) != 0)
  {
    return (undefined4 *) 0x0;
  }
  puVar1 = (undefined4 *) ((*((int *) (param_1 + 0xc4))) + (new_var2 = piVar2[param_2 + 1]));
  *param_3 = *puVar1;
  return puVar1 + 1;
}

