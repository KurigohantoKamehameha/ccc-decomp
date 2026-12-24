#include "game/funcs.h"
#include "game/layout.h"
#include "game/sg.h"
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned int undefined4;
extern int Sg_LoadPack_method;
extern int g_TaskList;
extern int Sg_vtable;
int Layout_Ctor();
int LoadScreen_SetMode();
int ScrollBar_Ctor();
int SgItem_Ctor();
int SgLines_Ctor();
int SgText_Ctor();
int SgAsset_Init();
int SgList_Ctor();
int Layout_Init();
int FadeRect_Ctor();
int Event_SetCurrentBusy();
int Task_SetPriority();
int __vec_new();
int SgState_Ctor();
int Sg_SetState();
int IntRing_Ctor();
int Sg_Ctor(Sg *param_1, undefined4 param_2, undefined4 param_3)
{
  List_Init(param_1, 0);
  param_1->vtable = &Sg_vtable;
  Layout_Init((Layout *)((char *)&param_1->layout));
  Layout_Init((Layout *)((char *)&param_1->layoutB0));
  Layout_Init((Layout *)((char *)&param_1->layout110));
  Layout_Init((Layout *)((char *)&param_1->profileLayout));
  Layout_Init((Layout *)((char *)&param_1->profileBarLayout));
  SgState_Ctor((char *)&param_1->state);
  Layout_Ctor((Layout *)((char *)&param_1->indicator));
  SgAsset_Init((char *)&param_1->asset);
  FadeRect_Ctor( (char *)&param_1->fade, 0xb4000000, 3, 1, 0);
  ScrollBar_Ctor((char *)&param_1->scrollBar);
  __vec_new( (char *)param_1->items, 0xc, 0x60, SgItem_Ctor);
  SgLines_Ctor((char *)param_1->lines);
  __vec_new( (char *)param_1->texts, 5, 0x800, SgText_Ctor);
  SgList_Ctor((char *)param_1->f35A0);
  IntRing_Ctor((char *)param_1->rings);
  IntRing_Ctor((char *)&param_1->rings[1]);
  g_TaskList = g_TaskList;
  IntRing_Ctor((char *)&param_1->rings[2]);
  IntRing_Ctor((char *)&param_1->rings[3]);
  param_1->mode = 0;
  param_1->f36E4 = param_2;
  param_1->f36E8 = param_3;
  param_1->f36EC = 0xffffffff;
  param_1->f36F0 = 1;
  Event_SetCurrentBusy();
  List_PushBack(g_TaskList, param_1);
  Task_SetPriority(param_1, 7);
  Sg_SetState( (char *)&param_1->state, &Sg_LoadPack_method, 0);
  LoadScreen_SetMode(0);
  return param_1;
}
