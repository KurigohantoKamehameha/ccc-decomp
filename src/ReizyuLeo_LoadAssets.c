#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char s_interface_reizyu_leo_rei_10_dat[1];
extern char s_interface_reizyu_leo_rei_10_mot_mob[1];
extern char s_interface_reizyu_leo_rei_10_txb[1];
extern int g_TaskList;
extern int ReizyuLeo_vtable;
int Layout_Setup();
int Task_SetPriority();

int ReizyuLeo_LoadAssets(int param_1)

{
  int iVar1;
  int iVar2;

  List_Init(param_1,0);
  iVar2 = param_1 + 0x50;
  *(undefined **)(param_1 + 0x44) = &ReizyuLeo_vtable;
  Layout_Init(iVar2);
  iVar1 = LayoutRes_Load(s_interface_reizyu_leo_rei_10_dat,0x447,1);
  if (((iVar1 != 0) &&
      (iVar1 = ResTable_Add(s_interface_reizyu_leo_rei_10_mot_mob,0x446), iVar1 != 0)) &&
     (iVar1 = TexBank_Load(s_interface_reizyu_leo_rei_10_txb,0x146,0), iVar1 != 0)) {
    Layout_Setup(iVar2,0x447,0x446,0x146,1,1);
    Layout_PlayMotion(iVar2,0,1,0);
    List_PushBack(g_TaskList,param_1);
    Task_SetPriority(param_1,7);
  }
  return param_1;
}
