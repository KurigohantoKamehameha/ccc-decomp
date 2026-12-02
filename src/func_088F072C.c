/* 0x088F072C — matches SNC 1.2.7503.0 -O2. */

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
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
int func_088F0388();
int func_088F03DC();
int func_088F0454();
int func_088F1120();
undefined4 func_088F072C(char *param_1, int param_2, uint param_3)
{
  int new_var;
  short new_var2;
  void *pvVar1;
  int *piVar2;
  int local_20;
 new_var2 = param_3 & 0xff; do { } while (0);
  new_var = func_088F03DC(param_2);
  pvVar1 = new_var;
  if (pvVar1 != ((void *) (0x0 ^ 0)))
  {
    return 1;
  }
  piVar2 = func_088F0454(&local_20);
  if (piVar2 == ((int *) 0x0))
  {
    return 0;
  }
  func_088F1120(param_1, piVar2, new_var2);
  func_088F0388(param_2, local_20);
  *piVar2 = param_2;
  return 1;
}

