typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char s_interface_gameover_gov_bin[1];
extern char s_cgr_01[1];
extern char s_cgr_02[1];
extern char s_csr_00[1];
extern int g_TaskList;
int FileBuf_Load();
int LayoutRes_Get();
int Mob_SetPartFrame();
int Mob_SetPartPriority();
int Mob_SetPartImage();
int Mob_FindPart();
int Mob_CreateOrFail();
int Task_SetPriority();
int List_PushBack();

void GameOver_SetupLayout(int param_1)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;

  FileBuf_Load((void *)(param_1 + 0x1a0),(int)s_interface_gameover_gov_bin);
  uVar1 = LayoutRes_Get(0x3d,1);
  puVar2 = Mob_CreateOrFail(1,uVar1,-1,0,0);
  *(uint **)(param_1 + 0x48) = puVar2;
  *(undefined4 *)puVar2[7] = 0x1a;
  iVar3 = Mob_FindPart(*(int *)(*(int *)(param_1 + 0x48) + 4),s_cgr_01);
  Mob_SetPartPriority(*(void **)(*(int *)(param_1 + 0x48) + 4),iVar3,0xe);
  iVar3 = Mob_FindPart(*(int *)(*(int *)(param_1 + 0x48) + 4),s_cgr_02);
  Mob_SetPartPriority(*(void **)(*(int *)(param_1 + 0x48) + 4),iVar3,0xe);
  uVar1 = LayoutRes_Get(0x3e,1);
  puVar2 = Mob_CreateOrFail(1,uVar1,-1,0,0);
  *(uint **)(param_1 + 0x4c) = puVar2;
  *(undefined4 *)puVar2[7] = 0x1a;
  *(undefined4 *)(param_1 + 0x54) = 0;
  *(undefined4 *)(param_1 + 0x5c) = 0;
  iVar3 = Mob_FindPart(*(int *)(*(int *)(param_1 + 0x4c) + 4),s_csr_00);
  if (iVar3 != -1) {
    Mob_SetPartFrame(*(void **)(*(int *)(param_1 + 0x4c) + 4),iVar3,0x134);
    Mob_SetPartImage(*(void **)(*(int *)(param_1 + 0x4c) + 4),iVar3,0,0x134000f);
  }
  List_PushBack(g_TaskList,param_1);
  Task_SetPriority(param_1,7);
  return;
}
