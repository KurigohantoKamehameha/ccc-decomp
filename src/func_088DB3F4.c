/* 0x088DB3F4 — matches SNC 1.2.7503.0 -O2. */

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
int func_088DB2E4();
void func_088DB3F4(undefined4 param_1, int param_2)
{
  uint *puVar1;
  uint uVar2;
  puVar1 = (uint *) func_088DB2E4();
  if (puVar1 != ((uint *) 0x0))
  {
    if (!(param_2 == 0))
    {
      uVar2 = (*puVar1) & 0xfffffffe;
    }
    else
    {
      uVar2 = (*puVar1) | 1;
    }
    *puVar1 = uVar2;
  }
  return;
}

