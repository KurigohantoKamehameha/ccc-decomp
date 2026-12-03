typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int D_08A2D340;
int func_0889C9E0();
int Mem_Free();
int func_088E59CC();
int List_Release();

void func_08958290(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(undefined **)(param_1 + 0x44) = &D_08A2D340;
    *(undefined1 *)(param_1 + 0x34) = 1;
    if (*(int *)(param_1 + 0x48) != 0) {
      func_088E59CC();
    }
    func_0889C9E0(param_1 + 0x50,2);
    List_Release(param_1,0);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
  return;
}
