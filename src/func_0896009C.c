/* 0x0896009C — matches SNC 1.2.7503.0 -O2. */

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
void func_088F6040(int param_1, char param_2);
void func_0896009C(int param_1)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  iVar1 = *((int *) (param_1 + 0x1a0));
  iVar4 = 0;
  iVar3 = 0;
  if (iVar4 < iVar1)
  {
    do
    {
      piVar2 = (int *) ((*((int *) (param_1 + 0x10))) + iVar3);
      if ((piVar2[1] != 0) && ((*piVar2) != 0))
      {
        if (!(((*((uint *) ((*piVar2) + 0xec))) & 0x10000) == 0))
        {
          func_088F6040(piVar2[2], 0);
          iVar1 = *((int *) (param_1 + 0x1a0));
        }
        else
        {
          func_088F6040(piVar2[2], 1);
          iVar1 = *((int *) (param_1 + 0x1a0));
        }
      }
      iVar4 += 1;
      iVar3 = iVar3 + 0xc;
    }
    while (iVar4 < iVar1);
  }
  return;
}

