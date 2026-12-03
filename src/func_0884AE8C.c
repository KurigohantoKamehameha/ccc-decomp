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
void func_0884AE3C(int *param_1, uint param_2);
typedef struct Sub { char p[0x1E0]; int v; } Sub;
void func_0884AE8C(unsigned int *param_1, int param_2)
{
  int iVar1;
  if (param_1[1] != 0)
  {
    if (param_2 == 0)
    {
      param_1[0x19] = -1;
      param_1[0x18] = -1;
      func_0884AE3C(param_1, 0xff282828);
      return;
    }
    param_1[0x19] = 0;
    param_1[0x18] = param_2;
    param_1[0x1a] = (iVar1 = ((Sub *)((*param_1) + 0x10))[0].v);
    param_1[0x1b] = -0xd7d7d8;
    param_1[0x1c] = param_1[0x1a];
  }
  return;
}
