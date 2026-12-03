typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int func_08805588();
int func_08856818();
int func_08856860();
int func_0885B2B8();
int func_08873C34();
int func_0888CD5C();
int func_0889C924();
int func_0889C9AC();
int Layout_Init();
int func_088B9400();
int func_088BA844();
int __vec_new();

int BattleHud_Init(int param_1)

{
  Layout_Init();
  Layout_Init(param_1 + 0x60);
  __vec_new(param_1 + 0xc0,2,0x60,Layout_Init);
  Layout_Init(param_1 + 0x180);
  Layout_Init(param_1 + 0x1e0);
  __vec_new(param_1 + 0x240,2,0x60,Layout_Init);
  Layout_Init(param_1 + 0x300);
  Layout_Init(param_1 + 0x360);
  Layout_Init(param_1 + 0x3c0);
  Layout_Init(param_1 + 0x420);
  Layout_Init(param_1 + 0x480);
  __vec_new(param_1 + 0x4e0,2,0x50,func_088B9400);
  func_088BA844(param_1 + 0x580,0xc0000000,5,0,0);
  func_088BA844(param_1 + 0x5b0,0xc0000000,2,0,0);
  func_08873C34(param_1 + 0x5e0);
  func_08805588(param_1 + 0x710);
  func_08856818(param_1 + 0x720);
  func_08856860(param_1 + 0x730);
  *(undefined4 *)(param_1 + 0x858) = 0;
  *(undefined4 *)(param_1 + 0x854) = 0;
  *(undefined4 *)(param_1 + 0x848) = 0;
  *(undefined4 *)(param_1 + 0x844) = 0;
  *(undefined4 *)(param_1 + 0x840) = 0;
  *(undefined4 *)(param_1 + 0x850) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x84c) = 0xffffffff;
  func_0888CD5C(param_1 + 0x920);
  func_0889C9AC(param_1 + 0x980);
  __vec_new(param_1 + 0xa10,3,0x40,func_0889C924);
  func_0885B2B8(param_1);
  return param_1;
}
