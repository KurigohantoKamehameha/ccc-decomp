typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int D_08A2D178;
int Mem_Free();
int func_0890E5BC();
int func_0890E5E8();
int List_Release();
int func_0893A76C();

void func_0893AFB8(int param_1,uint param_2)

{
  int iVar1;

  if (param_1 != 0) {
    iVar1 = param_1 + 0x130;
    *(undefined **)(param_1 + 0x44) = &D_08A2D178;
    if (*(int *)(param_1 + 0x48) != 0x100) {
      func_0890E5E8(iVar1);
    }
    if (iVar1 != 0) {
      func_0890E5BC(iVar1,0);
    }
    func_0893A76C(param_1 + 0x50,2);
    List_Release(param_1,0);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
  return;
}
