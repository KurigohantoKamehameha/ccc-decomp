typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_08A28C10;
extern int D_08A29A48;
extern int D_08A2C7F8;
undefined4 * func_08805588(undefined4 *param_1);
int func_08873CE8(int param_1,undefined4 param_2,undefined4 param_3);
undefined4 func_0888CD5C(undefined4 param_1);
void ModeSelect_LoadAssets(int param_1);
undefined4 * List_Init(undefined4 *param_1,undefined4 param_2);
void List_PushBack(int param_1,int param_2);

int func_0888DB1C(int param_1)

{
  List_Init(param_1,0);
  *(undefined **)(param_1 + 0x44) = &D_08A2C7F8;
  func_0888CD5C(param_1 + 0x50);
  func_08805588(param_1 + 0xb0);
  func_08873CE8(param_1 + 0xc0,2,1);
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(undefined4 *)(param_1 + 500) = 1;
  List_PushBack(D_08A29A48,param_1);
  ModeSelect_LoadAssets(param_1);
  D_08A28C10 = param_1;
  return param_1;
}
