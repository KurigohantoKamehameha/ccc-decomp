typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_08A2B510;
extern int D_08AF0CE0;
undefined4 * func_08940710(undefined4 *param_1);
undefined4 * func_089407B4(undefined4 *param_1);
void sceGuSetAllStatus(uint param_1);
void sceGuSetMatrix(undefined4 param_1,undefined4 param_2);

void func_08956B50(void)

{
  undefined4 uVar1;
  undefined1 auStack_90 [64];
  undefined1 auStack_50 [64];

  func_08940710(auStack_90);
  sceGuSetMatrix(0,auStack_90);
  uVar1 = func_089407B4(auStack_50);
  sceGuSetMatrix(1,uVar1);
  D_08AF0CE0 = D_08AF0CE0 & 0xfffffffd;
  sceGuSetAllStatus(D_08A2B510);
  return;
}
