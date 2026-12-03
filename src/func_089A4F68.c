typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_08A2D4B0;
void Mem_Free(undefined4 param_1);
void List_Release(undefined4 *param_1,uint param_2);

void func_089A4F68(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(undefined **)(param_1 + 0x44) = &D_08A2D4B0;
    *(undefined1 *)(param_1 + 0x34) = 1;
    List_Release(param_1,0);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
  return;
}
