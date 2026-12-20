typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_089B9518;
void Layout_SetPartNamed(undefined4 param_1,undefined4 param_2,undefined4 param_3);
undefined4 func_089A3370(int *param_1,undefined4 *param_2,uint param_3);
void func_089A33B0(int *param_1);

void func_0889E2FC(int param_1)

{
  undefined **ppuVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 local_20;

  func_089A33B0(param_1 + 0x36a0);
  func_089A33B0(param_1 + 14000);
  iVar2 = 0;
  ppuVar1 = &D_089B9518;
  do {
    puVar3 = *ppuVar1;
    local_20 = 0xffffffff;
    func_089A3370(param_1 + 0x36a0,&local_20,iVar2);
    Layout_SetPartNamed(param_1 + 0x50,puVar3,local_20);
    iVar2 = iVar2 + 1;
    ppuVar1 = ppuVar1 + 2;
  } while (iVar2 < 9);
  return;
}
