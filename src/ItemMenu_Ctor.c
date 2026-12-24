#include "game/funcs.h"
#include "game/layout.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int ItemMenu_LoadPack_method;
extern int g_TaskList;
extern int ItemMenu_vtable;
int FileBuf_Ctor();
int Layout_Ctor();
int ScrollBar_Ctor();
int Layout_Init();
int ListCursor_Ctor();
int Task_SetPriority();
int __vec_new();
int ItemMenuIcon_Ctor();
int ItemMenuRow_Ctor();
int ItemMenuState_Ctor();
int ItemMenu_SetState();

int ItemMenu_Ctor(int param_1)

{
  List_Init(param_1,0);
  *(undefined **)(param_1 + 0x44) = &ItemMenu_vtable;
  Layout_Init((Layout *)(param_1 + 0x50));
  __vec_new(param_1 + 0xb0,6,0x140,ItemMenuRow_Ctor);
  __vec_new(param_1 + 0x830,2,0xa0,ItemMenuIcon_Ctor);
  Layout_Ctor((Layout *)(param_1 + 0x970));
  ListCursor_Ctor(param_1 + 0x9d0);
  ListCursor_Ctor(param_1 + 0x9dc);
  ScrollBar_Ctor(param_1 + 0x9f0);
  FileBuf_Ctor(param_1 + 0xa80);
  ItemMenuState_Ctor(param_1 + 0xa8c);
  *(undefined4 *)(param_1 + 0xabc) = 0;
  *(undefined4 *)(param_1 + 0xac0) = 0;
  *(undefined1 *)(param_1 + 0xac4) = 0;
  List_PushBack(g_TaskList,param_1);
  Task_SetPriority(param_1,7);
  ItemMenu_SetState(param_1 + 0xa8c,&ItemMenu_LoadPack_method,0);
  return param_1;
}
