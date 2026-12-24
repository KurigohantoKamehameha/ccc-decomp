#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int SaveMenu_vtable;
void PopupDialog_Dtor(int param_1,uint param_2);
void GameFlagGuard_Dtor(int param_1,uint param_2);
void GameFlagGuard_Restore(char *param_1);
void FadeRect_Dtor(int param_1,uint param_2);
void SaveMenuState_Dtor(int param_1,uint param_2);

void SaveMenu_Dtor(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(undefined **)(param_1 + 0x44) = &SaveMenu_vtable;
    GameFlagGuard_Restore(param_1 + 0x2ba);
    if (*(code **)(param_1 + 0x2ac) != (code *)0x0) {
      (**(code **)(param_1 + 0x2ac))();
      *(undefined4 *)(param_1 + 0x2ac) = 0;
    }
    GameFlagGuard_Dtor(param_1 + 0x2ba,2);
    PopupDialog_Dtor(param_1 + 0x170,2);
    SaveMenuState_Dtor(param_1 + 0x14c,2);
    FileBuf_Dtor(param_1 + 0x140,2);
    FadeRect_Dtor(param_1 + 0x110,2);
    Layout_Dtor((Layout *)(param_1 + 0xb0),2);
    Layout_Delete((Layout *)(param_1 + 0x50),2);
    List_Release(param_1,0);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
  return;
}
