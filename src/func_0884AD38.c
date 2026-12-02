/* 0x0884AD38 — matches SNC 1.2.7503.0 -O2. */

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
int func_08988594();
int func_0899FF58();
void func_0884AD38(int *param_1)
{
  int iVar1;
  int iVar2;
  ;
  *param_1 = func_08988594(0, 5, 0x6c0, func_0899FF58);
  iVar1 = (iVar2 = 0);
  do
  {
    iVar2 = iVar2 + 1;
    *((undefined4 *) ((*param_1) + iVar1)) = 0;
    iVar1 = iVar1 + 0x6c0;
  }
  while (iVar2 < 5);
  return;
}

