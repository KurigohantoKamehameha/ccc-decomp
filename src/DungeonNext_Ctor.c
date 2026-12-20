typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int D_089B8530;
extern char D_089B8540[1];
extern char D_089B8564[1];
extern int D_08A29338;
extern int D_08A29A48;
extern int D_08A2C898;
int FileRef_Load();
int FileBuf_Ctor();
int FileRef_Set();
int Layout_Init();
int Layout_Setup();
int Layout_SetPartNamed();
int Layout_SetFlags();
int LayoutRes_Load();
int List_Init();
int func_0890F160();
int List_PushBack();

int DungeonNext_Ctor(int param_1)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  int iVar4;

  List_Init(param_1,0);
  iVar4 = param_1 + 0x50;
  *(undefined **)(param_1 + 0x44) = &D_08A2C898;
  Layout_Init(iVar4);
  *(undefined4 *)(param_1 + 0xb0) = 0;
  *(undefined4 *)(param_1 + 0xb4) = 0;
  FileBuf_Ctor(param_1 + 0xb8);
  *(undefined1 *)(param_1 + 0xc4) = 0;
  iVar1 = LayoutRes_Load(D_089B8540,0x4e,1);
  if ((iVar1 == 0) ||
     (iVar1 = FileRef_Load(D_089B8564,param_1 + 0xb0,param_1 + 0xb4),
     iVar1 == 0)) {
    return param_1;
  }
  FileRef_Set(param_1 + 0xb8,*(undefined4 *)(param_1 + 0xb0),*(undefined4 *)(param_1 + 0xb4));
  Layout_Setup(iVar4,0x4e,0,0x10,1,1);
  uVar3 = 0;
  ppuVar2 = &D_089B8530;
  do {
    Layout_SetPartNamed(iVar4,*ppuVar2,ppuVar2[1]);
    uVar3 = uVar3 + 1;
    ppuVar2 = ppuVar2 + 2;
  } while (uVar3 < 2);
  Layout_SetFlags(iVar4,D_08A29338);
  List_PushBack(D_08A29A48,param_1);
  func_0890F160(param_1,7);
  return param_1;
}
