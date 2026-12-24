#include "game/funcs.h"
#include "game/layout.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int EquipMenu_LoadPack_method;
extern int g_TaskList;
extern int EquipMenu_vtable;
int FileBuf_Ctor();
int PopupDialog_Ctor();
int PopupDialog_SetNoPause();
int PopupDialog_SetMode();
int PopupDialog_SetSelection();
int Layout_Ctor();
int ScrollBar_Ctor();
int Layout_Init();
int Surface_Ctor();
int ListCursor_Ctor();
int Task_SetPriority();
int __vec_new();
int EquipMenuState_Ctor();

int EquipMenu_Ctor(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;

  List_Init(param_1,0);
  *(undefined **)(param_1 + 0x44) = &EquipMenu_vtable;
  Layout_Init((Layout *)(param_1 + 0x50));
  __vec_new(param_1 + 0xb0,5,0x50,Surface_Ctor);
  __vec_new(param_1 + 0x240,2,0x50,Surface_Ctor);
  __vec_new(param_1 + 0x2e0,2,0x50,Surface_Ctor);
  __vec_new(param_1 + 0x380,2,0x50,Surface_Ctor);
  __vec_new(param_1 + 0x420,6,0x50,Surface_Ctor);
  __vec_new(param_1 + 0x600,6,0x50,Surface_Ctor);
  __vec_new(param_1 + 0x7e0,2,0x50,Surface_Ctor);
  Layout_Ctor((Layout *)(param_1 + 0x880));
  ListCursor_Ctor(param_1 + 0x8e0);
  EquipMenuState_Ctor(param_1 + 0x8ec);
  FileBuf_Ctor(param_1 + 0x91c);
  ScrollBar_Ctor(param_1 + 0x930);
  iVar1 = param_1 + 0x9c0;
  PopupDialog_Ctor(iVar1);
  *(undefined4 *)(param_1 + 0xaf0) = 0;
  *(undefined4 *)(param_1 + 0xaf4) = param_2;
  *(undefined4 *)(param_1 + 0xaf8) = param_3;
  *(undefined4 *)(param_1 + 0xafc) = 4;
  *(undefined1 *)(param_1 + 0xb00) = 0;
  *(undefined4 *)(param_1 + 0xb04) = 0;
  List_PushBack(g_TaskList,param_1);
  Task_SetPriority(param_1,7);
  PopupDialog_SetNoPause(iVar1,1);
  PopupDialog_SetMode(iVar1,1);
  PopupDialog_SetSelection(iVar1,1);
  Task_SetState(param_1 + 0x8ec,&EquipMenu_LoadPack_method,0);
  return param_1;
}
