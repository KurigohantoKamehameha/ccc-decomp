#include "game/item_param.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;

void Equip_GetSkillIcons(EquipParam *param_1,int param_2,undefined4 *param_3,undefined4 *param_4)

{
  if (param_1 != 0) {
    if (param_2 == 0) {
      if (param_1->skill1 < 0) {
        *param_3 = 0x134000e;
        *param_4 = 0xffffffff;
        return;
      }
      *param_3 = 0x134000e;
      *param_4 = 0x134000e;
      return;
    }
    if (param_2 == 1) {
      *param_3 = 0xffffffff;
      *param_4 = 0xffffffff;
    }
  }
  return;
}
