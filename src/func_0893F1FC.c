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
extern int D_08A2A378;
int LayoutRes_Get();
void func_0893F1FC(int param_1)
{
  int iVar1;
  D_08A2A378 = param_1;
  if (param_1 <= (1 - 1))
  {
    iVar1 = LayoutRes_Get(0x20, 1);
    *((undefined4 *) (iVar1 + 0xd0)) = 0;
    iVar1 = LayoutRes_Get(0x23, 0);
    if (iVar1 != 0)
    {
      *((undefined4 *) (iVar1 + 0xd0)) = 0;
    }
  }
  else
  {
    iVar1 = LayoutRes_Get(0x20, 1);
    *((int *) (iVar1 + 0xd0)) = param_1;
    iVar1 = LayoutRes_Get(0x23, 1);
    if (iVar1 != 0)
    {
      *((int *) (iVar1 + 0xd0)) = param_1;
    }
  }
  return;
}
