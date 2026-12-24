typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
undefined4 LookAtNpc_FindInTable1(int param_1,undefined4 *param_2,undefined4 *param_3);
undefined4 LookAtNpc_FindInTable2(int param_1,undefined4 *param_2,undefined4 *param_3);

undefined4 LookAtNpc_HasParams(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_20;
  undefined4 local_1c;

  local_20 = 0;
  local_1c = 0;
  iVar1 = LookAtNpc_FindInTable1(param_1,&local_20,&local_1c);
  if (iVar1 == 1) {
    return 1;
  }
  uVar2 = LookAtNpc_FindInTable2(param_1,&local_20,&local_1c);
  return uVar2;
}
