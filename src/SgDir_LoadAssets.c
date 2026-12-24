#include "game/sg_dir.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int SgDir_UpdateOpen_method;
extern int SgDir_Unload_method;
extern char s_interface_sg_dir_sg_dir_all_dat[1];
extern char s_interface_sg_dir_sg_dir_mot_mob[1];
extern char s_interface_sg_dir_sg_dir_txb[1];
extern int g_Sound;

int LayoutRes_Load();
int ResTable_Add();
int TexBank_Load();
int Sound_LoadBank();
int SgDir_SetState();

extern int g_SgDirText[2];
void SgDir_LoadAssets(SgDir *param_1)

{
  int iVar1;

  if (param_1->state.phase == 0) {
    g_SgDirText[0] = 0;
    g_SgDirText[1] = 0;
    iVar1 = LayoutRes_Load(s_interface_sg_dir_sg_dir_all_dat,0x428,1);
    if (((iVar1 == 0) ||
        (iVar1 = ResTable_Add(s_interface_sg_dir_sg_dir_mot_mob,0x428), iVar1 == 0)) ||
       (iVar1 = TexBank_Load(s_interface_sg_dir_sg_dir_txb,0x266,0), iVar1 == 0)) {
      SgDir_SetState( (char *)&param_1->state,&SgDir_Unload_method,0);
    }
    else {
      Sound_LoadBank(g_Sound,0xd);
      SgDir_SetState( (char *)&param_1->state,&SgDir_UpdateOpen_method,0);
    }
  }
  return;
}
