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
bool func_0884B8CC(int param_1);
bool func_0884B8E0(int param_1);
undefined4 func_0886547C(int param_1, int param_2)
{
  int iVar1;
  undefined4 uVar2;
  uVar2 = 0;
  if ((param_1 == 0) || (param_1 == 5))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 1) && (param_2 == 2))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 2) && (param_2 == 1))
  {
    param_1 = param_1;
    uVar2 = 1;
  }
  else
    if ((param_1 == 3) && (param_2 == 3))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 4) && ((iVar1 = func_0884B8CC(param_2), iVar1 != 0)))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 6) && ((iVar1, (func_0884B8CC(param_2) != 0) && ((iVar1 = func_0884B8E0(param_2), iVar1 == 0)))))
  {
    uVar2 = 1;
  }
  return uVar2;
}
