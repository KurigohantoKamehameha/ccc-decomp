#include "game/funcs.h"
#include "game/layout.h"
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
int Sg_Ctor(int param_1, undefined4 param_2, undefined4 param_3)
{
  List_Init(param_1, 0);
  *((undefined **) (param_1 + 0x44)) = &Sg_vtable;
  Layout_Init((Layout *)(param_1 + 0x50));
  Layout_Init((Layout *)(param_1 + 0xb0));
  Layout_Init((Layout *)(param_1 + 0x110));
  Layout_Init((Layout *)(param_1 + 0x170));
  Layout_Init((Layout *)(param_1 + 0x1d0));
  SgState_Ctor(param_1 + 0x230);
  Layout_Ctor((Layout *)(param_1 + 0x260));
  SgAsset_Init(param_1 + 0x2c0);
  FadeRect_Ctor(param_1 + 0x2e0, 0xb4000000, 3, 1, 0);
  ScrollBar_Ctor(param_1 + 0x310);
  __vec_new(param_1 + 0x3a0, 0xc, 0x60, SgItem_Ctor);
  SgLines_Ctor(param_1 + 0x820);
  __vec_new(param_1 + 0xda0, 5, 0x800, SgText_Ctor);
  SgList_Ctor(param_1 + 0x35a0);
  IntRing_Ctor(param_1 + 0x36a0);
  IntRing_Ctor(param_1 + 14000);
  g_TaskList = g_TaskList;
  IntRing_Ctor(param_1 + 0x36c0);
  IntRing_Ctor(param_1 + 0x36d0);
  *((undefined4 *) (param_1 + 0x36e0)) = 0;
  *((undefined4 *) (param_1 + 0x36e4)) = param_2;
  *((undefined4 *) (param_1 + 0x36e8)) = param_3;
  *((undefined4 *) (param_1 + 0x36ec)) = 0xffffffff;
  *((undefined1 *) (param_1 + 0x36f0)) = 1;
  Event_SetCurrentBusy();
  List_PushBack(g_TaskList, param_1);
  Task_SetPriority(param_1, 7);
  Sg_SetState(param_1 + 0x230, &Sg_LoadPack_method, 0);
  LoadScreen_SetMode(0);
  return param_1;
}
