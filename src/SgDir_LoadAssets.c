typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int SgDir_UpdateOpen_method;
extern int SgDir_Unload_method;
extern char D_089B9F48[1];
extern char D_089B9F68[1];
extern char D_089B9F88[1];
extern int g_Sound;

int LayoutRes_Load();
int ResTable_Add();
int TexBank_Load();
int Sound_LoadBank();
int SgDir_SetState();

extern int g_SgDirText[2];
void SgDir_LoadAssets(int param_1)

{
  int iVar1;

  if (*(int *)(param_1 + 0x200) == 0) {
    g_SgDirText[0] = 0;
    g_SgDirText[1] = 0;
    iVar1 = LayoutRes_Load(D_089B9F48,0x428,1);
    if (((iVar1 == 0) ||
        (iVar1 = ResTable_Add(D_089B9F68,0x428), iVar1 == 0)) ||
       (iVar1 = TexBank_Load(D_089B9F88,0x266,0), iVar1 == 0)) {
      SgDir_SetState(param_1 + 0x1f0,&SgDir_Unload_method,0);
    }
    else {
      Sound_LoadBank(g_Sound,0xd);
      SgDir_SetState(param_1 + 0x1f0,&SgDir_UpdateOpen_method,0);
    }
  }
  return;
}
