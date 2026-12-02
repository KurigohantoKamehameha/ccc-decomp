/* 0x0887D65C — matches SNC 1.2.7503.0 -O2. */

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
int *func_08805684(int *param_1, int param_2);
uint func_088057A0(uint param_1);
undefined4 func_088866F4(undefined4 param_1, undefined4 *param_2, undefined4 *param_3);
undefined4 func_0887D65C(int param_1, int param_2)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int local_50[12];
  local_50[0] = -1;
  local_50[1] = 0xffffffff;
  local_50[2] = 0xffffffff;
  local_50[3] = 0xffffffff;
  local_50[4] = 0xffffffff;
  local_50[5] = 0xffffffff;
  local_50[6] = 0xffffffff;
  local_50[7] = 0xffffffff;
  local_50[8] = 0xffffffff;
  local_50[9] = 0xffffffff;
  local_50[10] = 0xffffffff;
  local_50[0xb] = 0xffffffff;
  uVar3 = 0;
  iVar1 = func_088866F4(param_2, local_50, local_50 + 6);
  if (iVar1 != 0)
  {
    iVar2 = local_50[0] + (-1);
    iVar1 = func_088057A0(local_50[0]);
    if (!(iVar1 == 0))
    {
      uVar3 = func_08805684(param_1 + 0x1314, (param_2 * 2) + 1);
    }
    else
    {
      iVar1 = func_088057A0(iVar2);
      if (iVar1 != 0)
      {
        uVar3 = func_08805684(param_1 + 0x1314, param_2 * 2);
      }
    }
  }
  return uVar3;
}

