typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Layout_Setup(int *param_1,int param_2,int param_3,int param_4,undefined1 param_5,char param_6);
void Layout_TryPlayMotion(int *param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4);
undefined4 Layout_SetPart(undefined4 param_1,int param_2,undefined4 param_3);
void func_088B81F8(undefined4 param_1,undefined4 param_2);
void func_088B8848(int *param_1,undefined4 param_2);

void func_0888CDD4(undefined4 param_1)

{
  Layout_Setup(param_1,0x40a,0x40a,0x134,0,0);
  Layout_SetPart(param_1,0,0x134000f);
  Layout_TryPlayMotion(param_1,0,1,0);
  func_088B81F8(param_1,0);
  func_088B8848(param_1,0xe);
  return;
}
