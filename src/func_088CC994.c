typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_08A29A48;
int LayoutRes_Get(int param_1,int param_2);
uint * func_088E5858(uint param_1,uint param_2,int param_3,uint param_4,int param_5);
void func_0890F160(int param_1,int param_2);
void func_0890F1EC(int param_1,undefined1 param_2);
void List_PushBack(int param_1,int param_2);

void func_088CC994(int param_1)

{
  undefined4 uVar1;
  int iVar2;

  uVar1 = LayoutRes_Get(0x41,1);
  iVar2 = func_088E5858(1,uVar1,0xffffffff,0,0);
  *(int *)(param_1 + 0x48) = iVar2;
  **(undefined4 **)(iVar2 + 0x1c) = 0x18;
  List_PushBack(D_08A29A48,param_1);
  func_0890F160(param_1,4);
  func_0890F1EC(param_1,0);
  return;
}
