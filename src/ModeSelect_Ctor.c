#include "game/funcs.h"
#include "game/layout.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int g_ModeSelect;
extern int g_TaskList;
extern int ModeSelect_vtable;
undefined4 * FileBuf_Ctor(undefined4 *param_1);
int PopupDialog_CtorEx(int param_1,undefined4 param_2,undefined4 param_3);
undefined4 Layout_Ctor(Layout *param_1);

int ModeSelect_Ctor(int param_1)

{
  List_Init(param_1,0);
  *(undefined **)(param_1 + 0x44) = &ModeSelect_vtable;
  Layout_Ctor((Layout *)(param_1 + 0x50));
  FileBuf_Ctor(param_1 + 0xb0);
  PopupDialog_CtorEx(param_1 + 0xc0,2,1);
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(undefined4 *)(param_1 + 500) = 1;
  List_PushBack(g_TaskList,param_1);
  ModeSelect_LoadAssets(param_1);
  g_ModeSelect = param_1;
  return param_1;
}
