typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
#define true 1
int MenuInput_IsLPressed();
int MenuInput_IsRPressed();
int MenuInput_IsLeftRightPressed();

bool MenuInput_IsLeftRightShoulderPressed(undefined1 param_1)

{
  int iVar1;

  iVar1 = MenuInput_IsLeftRightPressed(param_1);
  if (iVar1 == 1) {
    return true;
  }
  iVar1 = MenuInput_IsLPressed(param_1);
  if (iVar1 == 1) {
    return true;
  }
  iVar1 = MenuInput_IsRPressed(param_1);
  return iVar1 == 1;
}
