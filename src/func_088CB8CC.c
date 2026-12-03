typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_08A2CE60;
undefined4 func_0888CD5C(undefined4 param_1);
undefined4 * List_Init(undefined4 *param_1,undefined4 param_2);

int func_088CB8CC(int param_1)

{
  List_Init(param_1,0);
  *(undefined **)(param_1 + 0x44) = &D_08A2CE60;
  func_0888CD5C(param_1 + 0x50);
  *(undefined4 *)(param_1 + 0x4c) = 0;
  *(undefined4 *)(param_1 + 0xb0) = 0xffffffff;
  *(undefined4 *)(param_1 + 0xb4) = 0;
  *(undefined4 *)(param_1 + 0xb8) = 0;
  *(undefined4 *)(param_1 + 0x48) = 0;
  return param_1;
}
