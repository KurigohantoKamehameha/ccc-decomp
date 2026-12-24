#include "game/layout.h"

extern char s_interface_reizyu_rei_00_dat[1];
extern char s_interface_reizyu_rei_00_mob[1];
extern char s_interface_reizyu_rei_00_txb[1];
extern int g_TaskList;
extern int Reizyu_vtable;
int Layout_Init();
int Layout_Setup();
int Layout_PlayMotion();
int LayoutRes_Load();
int ResTable_Add();
int TexBank_Load();
int List_Init();
int Task_SetPriority();
int List_PushBack();

unsigned int * Reizyu_LoadAssets(unsigned int *param_1,int kind)
{
  void *pvVar1;
  int iVar2;
  Layout *p0;

  List_Init(param_1,0);
  p0 = param_1 + 0x14;
  param_1[0x11] = &Reizyu_vtable;
  Layout_Init(p0);
  pvVar1 = LayoutRes_Load(s_interface_reizyu_rei_00_dat,0x417,(void *)0x1);
  if (((pvVar1 == (void *)0x0) ||
      (pvVar1 = ResTable_Add(s_interface_reizyu_rei_00_mob,0x417), pvVar1 == (void *)0x0))
     || (iVar2 = TexBank_Load(s_interface_reizyu_rei_00_txb,0x13c,0), iVar2 == 0)) {
    return param_1;
  }
  Layout_Setup(p0,0x417,0x417,0x13c,'\x01','\x01');
  if (kind < 0) {
    kind = 0;
  }
  Layout_PlayMotion(p0,kind,'\x01','\0');
  List_PushBack(g_TaskList,(int)param_1);
  Task_SetPriority((int)param_1,7);
  return param_1;
}
