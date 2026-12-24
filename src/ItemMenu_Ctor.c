#include "game/funcs.h"
#include "game/layout.h"
#include "game/item_menu.h"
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

int ItemMenu_Ctor(ItemMenu *param_1)

{
  List_Init(param_1,0);
  param_1->vtable = &ItemMenu_vtable;
  Layout_Init((Layout *)((char *)&param_1->layout));
  __vec_new( (char *)param_1->rows,6,0x140,ItemMenuRow_Ctor);
  __vec_new( (char *)param_1->icons,2,0xa0,ItemMenuIcon_Ctor);
  Layout_Ctor((Layout *)((char *)&param_1->indicator));
  ListCursor_Ctor((char *)&param_1->itemCursor);
  ListCursor_Ctor((char *)&param_1->equipCursor);
  ScrollBar_Ctor((char *)&param_1->scrollBar);
  FileBuf_Ctor((char *)&param_1->text);
  ItemMenuState_Ctor((char *)&param_1->state);
  param_1->tab = 0;
  param_1->helpTab = 0;
  param_1->finished = 0;
  List_PushBack(g_TaskList,param_1);
  Task_SetPriority(param_1,7);
  ItemMenu_SetState( (char *)&param_1->state,&ItemMenu_LoadPack_method,0);
  return param_1;
}
