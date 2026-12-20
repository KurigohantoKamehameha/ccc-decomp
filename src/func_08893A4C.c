typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_08A29338;
undefined4 Layout_IsMotionEnd(int *param_1);
void Layout_SetFlags(int *param_1,uint param_2);
bool func_088B8838(int param_1,uint param_2);
void Layout_Update(int *param_1);

void func_08893A4C(int param_1)

{
  int iVar1;
  int iVar2;

  iVar2 = param_1 + 0x50;
  iVar1 = func_088B8838(iVar2,D_08A29338);
  if (iVar1 == 0) {
    if ((*(int *)(param_1 + 0x58) == 0x13) && (iVar1 = Layout_IsMotionEnd(iVar2), iVar1 != 0)) {
      Layout_SetFlags(iVar2,D_08A29338);
      return;
    }
    Layout_Update(iVar2);
  }
  return;
}
