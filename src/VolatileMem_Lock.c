typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_08A296F0;
extern int D_08A296F4;
int sceKernelVolatileMemLock();

undefined4 VolatileMem_Lock(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;

  iVar1 = sceKernelVolatileMemLock(0,&D_08A296F0,&D_08A296F4);
  if (iVar1 < 0) {
    D_08A296F0 = 0;
    *param_1 = 0;
    D_08A296F4 = 0;
    *param_2 = 0;
    return 0;
  }
  *param_1 = D_08A296F0;
  *param_2 = D_08A296F4;
  return 1;
}
