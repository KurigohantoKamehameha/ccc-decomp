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
int func_08821DD8();
undefined4 func_0882171C(int param_1, int param_2)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  if (((*((uint *) (param_1 + 0x1c))) & 0x80000080) != 0)
  {
    return 0;
  }
  uVar2 = *((uint *) (param_1 + 0x40));
  if ((uVar2 & 0x4000000) == 0)
  {
    uVar3 = *((uint *) (param_1 + 0x48));
  }
  else
  {
    if (param_2 != 0)
    {
      goto LAB_08821778;
    }
    ;
  }
  if (((*((uint *) (param_1 + 0x48))) & 1) != 0)
  {
    return 0;
  }
  if ((uVar2 & 0x200) != 0)
  {
    return 0;
  }
  LAB_08821778:
  if ((((uVar2 & 0x20000) == 0) && ((iVar1 = func_08821DD8(*((int *) (param_1 + 0x14))), iVar1 == 0))) && ((*((int *) (param_1 + 0xd4))) == 0))
  {
    return 1;
  }

  return 0;
}
