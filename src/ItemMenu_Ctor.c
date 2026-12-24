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

int ItemMenu_Ctor(ItemMenu *menu)
{
  List_Init(menu,0);
  menu->vtable = &ItemMenu_vtable;
  Layout_Init((Layout *)((char *)&menu->layout));
  __vec_new( (char *)menu->rows,6,0x140,ItemMenuRow_Ctor);
  __vec_new( (char *)menu->icons,2,0xa0,ItemMenuIcon_Ctor);
  Layout_Ctor((Layout *)((char *)&menu->indicator));
  ListCursor_Ctor((char *)&menu->itemCursor);
  ListCursor_Ctor((char *)&menu->equipCursor);
  ScrollBar_Ctor((char *)&menu->scrollBar);
  FileBuf_Ctor((char *)&menu->text);
  ItemMenuState_Ctor((char *)&menu->state);
  menu->tab = 0;
  menu->helpTab = 0;
  menu->finished = 0;
  List_PushBack(g_TaskList,menu);
  Task_SetPriority(menu,7);
  ItemMenu_SetState( (char *)&menu->state,&ItemMenu_LoadPack_method,0);
  return menu;
}
