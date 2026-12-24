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
int Sg_Ctor(Sg *sg, undefined4 param_2, undefined4 param_3)
{
  List_Init(sg, 0);
  sg->vtable = &Sg_vtable;
  Layout_Init((Layout *)((char *)&sg->layout));
  Layout_Init((Layout *)((char *)&sg->layoutB0));
  Layout_Init((Layout *)((char *)&sg->layout110));
  Layout_Init((Layout *)((char *)&sg->profileLayout));
  Layout_Init((Layout *)((char *)&sg->profileBarLayout));
  SgState_Ctor((char *)&sg->state);
  Layout_Ctor((Layout *)((char *)&sg->indicator));
  SgAsset_Init((char *)&sg->asset);
  FadeRect_Ctor( (char *)&sg->fade, 0xb4000000, 3, 1, 0);
  ScrollBar_Ctor((char *)&sg->scrollBar);
  __vec_new( (char *)sg->items, 0xc, 0x60, SgItem_Ctor);
  SgLines_Ctor((char *)sg->lines);
  __vec_new( (char *)sg->texts, 5, 0x800, SgText_Ctor);
  SgList_Ctor((char *)sg->f35A0);
  IntRing_Ctor((char *)sg->rings);
  IntRing_Ctor((char *)&sg->rings[1]);
  g_TaskList = g_TaskList;
  IntRing_Ctor((char *)&sg->rings[2]);
  IntRing_Ctor((char *)&sg->rings[3]);
  sg->mode = 0;
  sg->f36E4 = param_2;
  sg->f36E8 = param_3;
  sg->f36EC = 0xffffffff;
  sg->f36F0 = 1;
  Event_SetCurrentBusy();
  List_PushBack(g_TaskList, sg);
  Task_SetPriority(sg, 7);
  Sg_SetState( (char *)&sg->state, &Sg_LoadPack_method, 0);
  LoadScreen_SetMode(0);
  return sg;
}
